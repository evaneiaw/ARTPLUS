// DumpTargets.java - resolve string/vftable anchors to functions and decompile them.
// Run: analyzeHeadless <proj> <name> -process DocumentWarp.dll -noanalysis
//      -scriptPath H:\Desktop\ArtPlus\tools\ghidra_analysis\scripts
//      -postScript DumpTargets.java

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.*;

public class DumpTargets extends GhidraScript {

    private static final String OUT = "H:/Desktop/ArtPlus/tools/ghidra_analysis/DocumentWarp_v240";

    private static final String[] STRING_ANCHORS = {
        "18009d448", // "CreateCompoundsForCreateWarpGrid"
        "18009d4c0", // "FitGridOnOriginalPaths"
        "1800a2fd0", // "CreateCompoundFromWarpGrid"
        "1800a1b18", // "Esko_WarpGrid"
        "1800a24e8", // "Esko_WarpedArt"
        "1800a0638", // "DocumentWarp.WarpLayer"
        "1800a2098", // "DocumentWarp::GridInfoResources"
        "1800a0318"  // "Warp Layer"
    };

    // vftables of the anonymous-namespace serialization writers
    private static final String[] VFTABLES = { "1800a1b48", "1800a2670" };

    @Override
    protected void run() throws Exception {
        File dir = new File(OUT);
        File decDir = new File(dir, "decompiled_targets");
        decDir.mkdirs();
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        Memory mem = currentProgram.getMemory();
        ReferenceIterator refIter = currentProgram.getReferenceManager().getReferenceIterator(
            currentProgram.getMinAddress());

        Map<String, Set<String>> stringRefs = new LinkedHashMap<>();
        for (String a : STRING_ANCHORS) stringRefs.put(a, new TreeSet<>());

        while (refIter.hasNext() && !monitor.isCancelled()) {
            Reference r = refIter.next();
            String to = r.getToAddress().toString();
            if (stringRefs.containsKey(to)) {
                Function f = getFunctionContaining(r.getFromAddress());
                stringRefs.get(to).add(r.getFromAddress() + " in " +
                    (f == null ? "<no function>" : f.getEntryPoint() + " " + f.getName()));
            }
        }

        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(dir, "anchors.txt")))) {
            for (Map.Entry<String, Set<String>> e : stringRefs.entrySet()) {
                pw.println("STRING " + e.getKey() + " xrefs=" + e.getValue().size());
                for (String s : e.getValue()) pw.println("   " + s);
            }
            for (String vt : VFTABLES) {
                Address base = toAddr(vt);
                pw.println("VFTABLE " + vt);
                for (int i = 0; i < 24; i++) {
                    Address slot = base.add((long) i * 8);
                    try {
                        long v = mem.getLong(slot);
                        Address t = toAddr(v);
                        Function f = getFunctionAt(t);
                        if (f == null) f = getFunctionContaining(t);
                        pw.println(String.format("   +0x%02x -> %s %s", i * 8, t,
                            f == null ? "<data>" : f.getEntryPoint() + " " + f.getName()));
                    } catch (Exception ex) {
                        pw.println("   +0x" + Integer.toHexString(i * 8) + " unreadable");
                    }
                }
            }
        }

        // decompile every distinct function discovered in string xrefs and vftables
        Set<Address> targets = new LinkedHashSet<>();
        for (Set<String> refs : stringRefs.values()) {
            for (String s : refs) {
                int i = s.indexOf(" 0x"); // "from-addr in 0xENTRY name"
                String tail = s.substring(s.indexOf(" in ") + 4);
                if (tail.startsWith("<")) continue;
                String entry = tail.split(" ")[0];
                Function f = getFunctionAt(toAddr(entry));
                if (f != null) targets.add(f.getEntryPoint());
            }
        }
        for (String vt : VFTABLES) {
            Address base = toAddr(vt);
            for (int i = 0; i < 24; i++) {
                try {
                    long v = mem.getLong(base.add((long) i * 8));
                    Function f = getFunctionAt(toAddr(v));
                    if (f == null) f = getFunctionContaining(toAddr(v));
                    if (f != null) targets.add(f.getEntryPoint());
                } catch (Exception ex) { /* ignore */ }
            }
        }

        try (PrintWriter idx = new PrintWriter(new FileWriter(new File(dir, "targets_index.csv")))) {
            idx.println("Address,Name,Signature,Callers,Callees,BodySize,File");
            for (Address a : targets) {
                Function f = getFunctionAt(a);
                if (f == null) continue;
                StringBuilder sb = new StringBuilder();
                sb.append("// ").append(f.getEntryPoint()).append("  ").append(f.getName()).append("\n");
                sb.append("// ").append(f.getPrototypeString(false, false)).append("\n");
                DecompileResults res = dec.decompileFunction(f, 90, monitor);
                if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    sb.append(res.getDecompiledFunction().getC());
                } else {
                    sb.append("// DECOMPILE FAILED: ").append(res == null ? "null" : res.getErrorMessage()).append("\n");
                }
                String safe = f.getName().replaceAll("[^A-Za-z0-9_.$@?]", "_");
                if (safe.length() > 80) safe = safe.substring(0, 80);
                String fname = f.getEntryPoint() + "_" + safe + ".c";
                try (PrintWriter pw = new PrintWriter(new FileWriter(new File(decDir, fname)))) {
                    pw.print(sb.toString());
                }
                List<String> callers = new ArrayList<>();
                for (Function c : f.getCallingFunctions(monitor)) callers.add(c.getEntryPoint() + " " + c.getName());
                List<String> callees = new ArrayList<>();
                for (Function c : f.getCalledFunctions(monitor)) callees.add(c.getEntryPoint() + " " + c.getName());
                idx.println(String.format("%s,%s,%s,\"%s\",\"%s\",%d,%s", f.getEntryPoint(),
                    clean(f.getName()), clean(f.getPrototypeString(false, false)),
                    clean(String.join(" | ", callers)), clean(String.join(" | ", callees)),
                    f.getBody().getNumAddresses(), fname));
            }
        }
        println("DumpTargets done: " + targets.size() + " functions");
    }

    private String clean(String s) {
        if (s == null) return "";
        return s.replace("\"", "\"\"").replace("\n", " ").replace("\r", " ").replace(",", ";");
    }
}
