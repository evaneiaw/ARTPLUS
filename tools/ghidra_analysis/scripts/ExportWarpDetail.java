// ExportWarpDetail.java - DocumentWarp.dll evidence export (F-021)
// Exports functions, symbols, strings and decompiled C for functions whose
// name matches a warp-topic filter.
// Run: analyzeHeadless <proj> <name> -process DocumentWarp.dll -noanalysis
//      -scriptPath H:\Desktop\ArtPlus\tools\ghidra_analysis\scripts
//      -postScript ExportWarpDetail.java

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.*;

public class ExportWarpDetail extends GhidraScript {

    private static final String OUT = "H:/Desktop/ArtPlus/tools/ghidra_analysis/DocumentWarp_v240";

    private static final String[] TOPICS = {
        "WarpLayer", "GridInfoResources", "FitGridOnOriginalPaths", "CreateCompound",
        "CreateWarpGrid", "WarpedArt", "WarpGrid", "GridObject", "GridInfo", "GridNode",
        "WarpOptions", "WarpModule", "ConicalWarp", "ConicalLabel", "Esko_Warp",
        "ApplyWarp", "DoWarp", "Warp(", "Grid(", "GridFactory"
    };

    @Override
    protected void run() throws Exception {
        File dir = new File(OUT);
        dir.mkdirs();
        File decDir = new File(dir, "decompiled");
        decDir.mkdirs();

        exportFunctions(new File(dir, "functions.csv"));
        exportSymbols(new File(dir, "symbols.csv"));
        exportStrings(new File(dir, "strings.csv"));

        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);

        PrintWriter idx = new PrintWriter(new FileWriter(new File(dir, "decompiled_index.csv")));
        idx.println("Address,Name,Signature,Callers,Callees,File");
        int n = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            String nm = f.getName();
            boolean hit = false;
            for (String t : TOPICS) {
                if (nm.contains(t)) { hit = true; break; }
            }
            if (!hit) continue;
            if (f.isThunk()) continue;
            if (f.getBody().getNumAddresses() < 12) continue;

            StringBuilder sb = new StringBuilder();
            sb.append("// ").append(f.getEntryPoint()).append("  ").append(nm).append("\n");
            sb.append("// ").append(f.getPrototypeString(false, false)).append("\n");

            DecompileResults res = dec.decompileFunction(f, 60, monitor);
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                sb.append(res.getDecompiledFunction().getC());
            } else {
                sb.append("// DECOMPILE FAILED: ")
                  .append(res == null ? "null" : res.getErrorMessage()).append("\n");
            }

            String safe = nm.replaceAll("[^A-Za-z0-9_.$@?]", "_");
            if (safe.length() > 90) safe = safe.substring(0, 90);
            String fname = f.getEntryPoint() + "_" + safe + ".c";
            try (PrintWriter pw = new PrintWriter(new FileWriter(new File(decDir, fname)))) {
                pw.print(sb.toString());
            }

            List<String> callers = new ArrayList<>();
            for (Function c : f.getCallingFunctions(monitor)) callers.add(c.getEntryPoint() + " " + c.getName());
            List<String> callees = new ArrayList<>();
            for (Function c : f.getCalledFunctions(monitor)) callees.add(c.getEntryPoint() + " " + c.getName());

            idx.println(String.format("%s,%s,%s,\"%s\",\"%s\",%s",
                f.getEntryPoint(), clean(nm), clean(f.getPrototypeString(false, false)),
                clean(String.join(" | ", callers)), clean(String.join(" | ", callees)), fname));
            n++;
        }
        idx.close();
        println("Decompiled " + n + " functions to " + decDir.getAbsolutePath());
    }

    private void exportFunctions(File outFile) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("Address,Name,Namespace,Signature,BodySize,Callers,Callees");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            int c = 0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                pw.println(String.format("%s,%s,%s,%s,%d,%d,%d",
                    f.getEntryPoint(), clean(f.getName()),
                    clean(f.getParentNamespace() == null ? "" : f.getParentNamespace().getName()),
                    clean(f.getPrototypeString(false, false)),
                    f.getBody().getNumAddresses(),
                    f.getCallingFunctions(monitor).size(),
                    f.getCalledFunctions(monitor).size()));
                c++;
            }
            println("functions.csv: " + c);
        }
    }

    private void exportSymbols(File outFile) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("Address,Name,Type,Namespace");
            SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
            int c = 0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Symbol s = it.next();
                pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(s.getName()),
                    s.getSymbolType(), clean(s.getParentNamespace() == null ? "" : s.getParentNamespace().getName())));
                c++;
            }
            println("symbols.csv: " + c);
        }
    }

    private void exportStrings(File outFile) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("Address,String");
            DataIterator it = currentProgram.getListing().getDefinedData(true);
            int c = 0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Data d = it.next();
                String dt = d.getDataType().getName().toLowerCase();
                if (!dt.contains("string") && !dt.contains("unicode")) continue;
                Object v = d.getValue();
                if (v == null) continue;
                String s = v.toString();
                if (s.length() < 4) continue;
                pw.println(String.format("%s,\"%s\"", d.getAddress(), clean(s)));
                c++;
            }
            println("strings.csv: " + c);
        }
    }

    private String clean(String s) {
        if (s == null) return "";
        return s.replace("\"", "\"\"").replace("\n", " ").replace("\r", " ").replace(",", ";");
    }
}
