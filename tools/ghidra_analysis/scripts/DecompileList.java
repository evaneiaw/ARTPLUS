// DecompileList.java - decompile an explicit address list (DocumentWarp.dll, F-021)
// Run: analyzeHeadless <proj> <name> -process DocumentWarp.dll -noanalysis
//      -scriptPath H:\Desktop\ArtPlus\tools\ghidra_analysis\scripts
//      -postScript DecompileList.java

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.*;

public class DecompileList extends GhidraScript {

    private static final String OUT = "H:/Desktop/ArtPlus/tools/ghidra_analysis/DocumentWarp_v240/decompiled_core";

    private static final String[] ADDRS = {
        "180028960", // CreateGridFromFile
        "180038c50", // Grid::Grid(Key)
        "180038ca0", // GridNode(PointBase)
        "180038cd0", // GridNode(point, 5 optionals)
        "180029a20", // GetWarpGridFromParameters (a)
        "180029a40", // GetWarpGridFromParameters (b)
        "180029b70", // CreateGridObjectFromWarpGrid
        "18003ec10", // GridInfo(Key)
        "180042a00", // GetGridInfo
        "180042ab0", // SetGridInfo
        "18005ead0", // PlaceGrid
        "1800657d0", // RegenerateGridObject
        "18006b1f0", // CreateCompoundFromWarpGrid
        "18006c780", // ReleaseWarpedArt
        "18006d960", // WarpObjects
        "18006f1e0", // WarpedArt(ctor with GridInfo+TransformationBase+WarpInfo)
        "1800219a0", // FitGridOnOriginalPaths / CreateCompoundsForCreateWarpGrid consumer
        "180069430"  // WarpOptions ctor
    };

    @Override
    protected void run() throws Exception {
        File decDir = new File(OUT);
        decDir.mkdirs();
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);

        try (PrintWriter idx = new PrintWriter(new FileWriter(new File(decDir, "index.csv")))) {
            idx.println("Address,Name,Signature,BodySize,Callers,Callees,File");
            for (String a : ADDRS) {
                Address addr = toAddr(a);
                Function f = getFunctionAt(addr);
                if (f == null) f = getFunctionContaining(addr);
                if (f == null) {
                    println("NO FUNCTION AT " + a);
                    continue;
                }
                StringBuilder sb = new StringBuilder();
                sb.append("// ").append(f.getEntryPoint()).append("  ").append(f.getName()).append("\n");
                sb.append("// ").append(f.getPrototypeString(false, false)).append("\n");
                DecompileResults res = dec.decompileFunction(f, 120, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    sb.append(res.getDecompiledFunction().getC());
                } else {
                    sb.append("// DECOMPILE FAILED: ").append(res == null ? "null" : res.getErrorMessage()).append("\n");
                }
                String safe = f.getName().replaceAll("[^A-Za-z0-9_.$@?]", "_");
                if (safe.length() > 70) safe = safe.substring(0, 70);
                String fname = f.getEntryPoint() + "_" + safe + ".c";
                try (PrintWriter pw = new PrintWriter(new FileWriter(new File(decDir, fname)))) {
                    pw.print(sb.toString());
                }
                List<String> callers = new ArrayList<>();
                for (Function c : f.getCallingFunctions(monitor)) callers.add(c.getEntryPoint() + " " + c.getName());
                List<String> callees = new ArrayList<>();
                for (Function c : f.getCalledFunctions(monitor)) callees.add(c.getEntryPoint() + " " + c.getName());
                idx.println(String.format("%s,%s,%s,%d,\"%s\",\"%s\",%s", f.getEntryPoint(),
                    clean(f.getName()), clean(f.getPrototypeString(false, false)),
                    f.getBody().getNumAddresses(),
                    clean(String.join(" | ", callers)), clean(String.join(" | ", callees)), fname));
                println("ok " + f.getEntryPoint() + " " + f.getName());
            }
        }
    }

    private String clean(String s) {
        if (s == null) return "";
        return s.replace("\"", "\"\"").replace("\n", " ").replace("\r", " ").replace(",", ";");
    }
}
