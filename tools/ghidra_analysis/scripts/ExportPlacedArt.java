// ExportPlacedArt.java - full inventory + decompilation dump for F-023 (DocumentPlacedArt.dll v24.03.10017)
// Run: analyzeHeadless <proj> DocumentPlacedArt_v240 -postScript ExportPlacedArt.java -scriptPath <dir>

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class ExportPlacedArt extends GhidraScript {

    String OUT = "H:/Desktop/ArtPlus/rag/evidence/F-023/ghidra/raw/DocumentPlacedArt/";

    @Override
    protected void run() throws Exception {
        new File(OUT).mkdirs();
        exportInfo();
        exportFunctions();
        exportSymbols();
        exportStrings();
        exportCallGraph();
        exportDecompilation();
        println("ExportPlacedArt done -> " + OUT);
    }

    private PrintWriter pw(String name) throws Exception {
        return new PrintWriter(new FileWriter(new File(OUT, name)));
    }

    private String s(String v) {
        if (v == null) return "";
        return v.replace("\"", "\"\"").replace("\r", " ").replace("\n", " ").replace(",", ";");
    }

    private void exportInfo() throws Exception {
        PrintWriter w = pw("info.txt");
        w.println("program=" + currentProgram.getName());
        w.println("executablePath=" + currentProgram.getExecutablePath());
        w.println("executableFormat=" + currentProgram.getExecutableFormat());
        w.println("executableMD5=" + currentProgram.getExecutableMD5());
        w.println("executableSHA256=" + currentProgram.getExecutableSHA256());
        w.println("language=" + currentProgram.getLanguageID());
        w.println("compilerSpec=" + currentProgram.getCompilerSpec().getCompilerSpecID());
        w.println("imageBase=" + currentProgram.getImageBase());
        w.println("minAddress=" + currentProgram.getMinAddress());
        w.println("maxAddress=" + currentProgram.getMaxAddress());
        w.println("--- memory blocks ---");
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            w.printf("%s start=%s end=%s size=0x%X r=%b w=%b x=%b init=%b%n",
                b.getName(), b.getStart(), b.getEnd(), b.getSize(),
                b.isRead(), b.isWrite(), b.isExecute(), b.isInitialized());
        }
        w.println("--- function count ---");
        w.println(currentProgram.getFunctionManager().getFunctionCount());
        w.close();
        println("info.txt written");
    }

    private void exportFunctions() throws Exception {
        PrintWriter w = pw("functions.csv");
        w.println("address,name,returnType,paramCount,size,isThunk,isExternal,namespace");
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        int n = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            long size = 0;
            try { size = f.getBody().getNumAddresses(); } catch (Exception e) {}
            w.printf("%s,\"%s\",\"%s\",%d,0x%X,%b,%b,\"%s\"%n",
                f.getEntryPoint(), s(f.getName()), s(f.getReturnType().getName()),
                f.getParameterCount(), size, f.isThunk(), f.isExternal(),
                s(f.getParentNamespace() != null ? f.getParentNamespace().getName() : ""));
            n++;
        }
        w.close();
        println("functions.csv: " + n);
    }

    private void exportSymbols() throws Exception {
        PrintWriter w = pw("symbols.csv");
        w.println("address,name,type,parentNamespace,isExternal,isPrimary");
        SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
        int n = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Symbol sy = it.next();
            w.printf("%s,\"%s\",%s,\"%s\",%b,%b%n",
                sy.getAddress(), s(sy.getName()), sy.getSymbolType(),
                s(sy.getParentNamespace() != null ? sy.getParentNamespace().getName() : "global"),
                sy.isExternal(), sy.isPrimary());
            n++;
        }
        w.close();
        println("symbols.csv: " + n);
    }

    private void exportStrings() throws Exception {
        PrintWriter w = pw("strings.csv");
        w.println("address,string");
        DataIterator it = currentProgram.getListing().getDefinedData(true);
        int n = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Data d = it.next();
            String dt = d.getDataType().getName().toLowerCase();
            if (dt.contains("string") || dt.contains("unicode")) {
                Object v = d.getValue();
                if (v != null) {
                    w.printf("%s,\"%s\"%n", d.getAddress(), s(v.toString()));
                    n++;
                }
            }
        }
        w.close();
        println("strings.csv: " + n);
    }

    private void exportCallGraph() throws Exception {
        PrintWriter w = pw("callgraph.csv");
        w.println("callerAddr,callerName,calleeAddr,calleeName");
        int n = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            for (Function c : f.getCalledFunctions(monitor)) {
                w.printf("%s,\"%s\",%s,\"%s\"%n", f.getEntryPoint(), s(f.getName()),
                    c.getEntryPoint(), s(c.getName()));
                n++;
            }
        }
        w.close();
        println("callgraph.csv: " + n);

        // incoming refs (callers from references, not just function.getCalledFunctions)
        PrintWriter wi = pw("xrefs_in.csv");
        wi.println("targetAddr,targetName,fromAddr,fromFunc,refType");
        it = currentProgram.getFunctionManager().getFunctions(true);
        int m = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function from = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                wi.printf("%s,\"%s\",%s,\"%s\",%s%n", f.getEntryPoint(), s(f.getName()),
                    r.getFromAddress(), s(from != null ? from.getName() : ""), r.getReferenceType());
                m++;
            }
        }
        wi.close();
        println("xrefs_in.csv: " + m);
    }

    private void exportDecompilation() throws Exception {
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        PrintWriter w = pw("decompiled_all.c");
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        int n = 0, fail = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            if (f.isThunk() || f.isExternal()) continue;
            w.println("/* ============================================================");
            w.println(" * FUNC " + f.getEntryPoint() + "  " + f.getName());
            w.println(" * SIG  " + f.getPrototypeString(false, false));
            w.println(" * SIZE 0x" + Long.toHexString(f.getBody().getNumAddresses()));
            w.println(" * ============================================================ */");
            try {
                DecompileResults res = di.decompileFunction(f, 60, monitor);
                if (res != null && res.decompileCompleted()) {
                    w.println(res.getDecompiledFunction().getC());
                } else {
                    w.println("// DECOMP_FAIL " + (res != null ? res.getErrorMessage() : "null"));
                    fail++;
                }
            } catch (Exception e) {
                w.println("// DECOMP_ERROR " + e.getMessage());
                fail++;
            }
            n++;
        }
        w.close();
        di.dispose();
        println("decompiled_all.c: " + n + " functions, fails=" + fail);
    }
}
