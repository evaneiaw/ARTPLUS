import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolType;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.address.Address;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.Set;
import java.util.HashSet;

public class ExportF011 extends GhidraScript {
    private static final String OUT = "H:/Desktop/ArtPlus/rag/evidence/F-011/ghidra/raw";

    @Override
    protected void run() throws Exception {
        File outDir = new File(OUT);
        outDir.mkdirs();
        exportFunctions(outDir);
        exportImports(outDir);
        exportRtti(outDir);
        exportCrossReferences(outDir);
        exportStrings(outDir);
        exportCallGraph(outDir);
        println("ExportF011 complete for " + currentProgram.getName());
    }

    private String safe(String s) {
        if (s == null) return "";
        return s.replace("\"","\"\"").replace("\n"," ").replace("\r"," ").replace(",",";");
    }

    private void exportFunctions(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"functions.csv")))) {
            pw.println("Address,Name,Signature,ReturnType,ParameterCount");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            int n=0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                pw.println(String.format("%s,%s,%s,%s,%d",
                    f.getEntryPoint(), safe(f.getName()), safe(f.getSignature().getPrototypeString()),
                    safe(f.getReturnType().getName()), f.getParameterCount()));
                n++;
            }
            println("functions: " + n);
        }
    }

    private void exportImports(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"imports.csv")))) {
            pw.println("Address,Name,Namespace,DLL");
            // External symbols are imports
            SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
            int n=0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Symbol s = it.next();
                if (s.isExternal()) {
                    String ns = s.getParentNamespace()!=null?s.getParentNamespace().getName():"";
                    pw.println(String.format("%s,%s,%s,%s", s.getAddress(), safe(s.getName()), safe(ns), safe(ns)));
                    n++;
                }
            }
            println("imports: " + n);
        }
    }

    private void exportRtti(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"rtti.csv")))) {
            pw.println("Address,Name,Type,Namespace");
            SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
            int n=0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Symbol s = it.next();
                String nm = s.getName();
                // RTTI/vtable/class detection
                boolean isRtti = nm.startsWith("??_7") || nm.startsWith("??_8") || nm.startsWith("??_R")
                    || nm.contains("RTTI") || nm.contains("vftable") || nm.contains("vbtable")
                    || nm.contains("vftable") || nm.contains("vtable")
                    || s.getSymbolType() == SymbolType.CLASS;
                if (isRtti) {
                    pw.println(String.format("%s,%s,%s,%s", s.getAddress(), safe(nm),
                        s.getSymbolType(), s.getParentNamespace()!=null?s.getParentNamespace().getName():"global"));
                    n++;
                }
            }
            println("rtti/vtable/class symbols: " + n);
        }
    }

    private void exportCrossReferences(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"xrefs.csv")))) {
            pw.println("FromAddress,ToAddress,FromSymbol,ToSymbol,RefType");
            ReferenceManager rm = currentProgram.getReferenceManager();
            DataIterator di = currentProgram.getListing().getDefinedData(true);
            Set<Reference> seen = new HashSet<>();
            int n=0;
            while (di.hasNext() && !monitor.isCancelled()) {
                Data data = di.next();
                for (Reference r : rm.getReferencesFrom(data.getAddress())) {
                    if (seen.add(r)) {
                        Symbol fs = currentProgram.getSymbolTable().getPrimarySymbol(r.getFromAddress());
                        Symbol ts = currentProgram.getSymbolTable().getPrimarySymbol(r.getToAddress());
                        pw.println(String.format("%s,%s,%s,%s,%s", r.getFromAddress(), r.getToAddress(),
                            safe(fs!=null?fs.getName():""), safe(ts!=null?ts.getName():""), r.getReferenceType()));
                        n++;
                    }
                }
            }
            println("xrefs: " + n);
        }
    }

    private void exportStrings(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"strings.csv")))) {
            pw.println("Address,String");
            DataIterator di = currentProgram.getListing().getDefinedData(true);
            int n=0;
            while (di.hasNext() && !monitor.isCancelled()) {
                Data data = di.next();
                String dt = data.getDataType().getName();
                if (dt.contains("string") || dt.contains("String") || dt.contains("unicode")) {
                    Object v = data.getValue();
                    if (v != null) { pw.println(String.format("%s,\"%s\"", data.getAddress(), safe(v.toString()))); n++; }
                }
            }
            println("strings: " + n);
        }
    }

    private void exportCallGraph(File d) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(d,"callgraph.csv")))) {
            pw.println("CallerAddress,CallerName,CalleeAddress,CalleeName");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            int n=0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                for (Function c : f.getCalledFunctions(monitor)) {
                    pw.println(String.format("%s,%s,%s,%s", f.getEntryPoint(), safe(f.getName()),
                        c.getEntryPoint(), safe(c.getName())));
                    n++;
                }
            }
            println("callgraph: " + n);
        }
    }
}