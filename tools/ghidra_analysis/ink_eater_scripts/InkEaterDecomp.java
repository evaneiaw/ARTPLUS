// InkEaterDecomp.java - decompile an explicit comma-separated address list.
// Usage: -postScript InkEaterDecomp.java <outDir> <0xADDR,0xADDR,...>
// Writes <outDir>/decomp_<addr>.c : header (name, namespace, signature, size, callers,
// callees, referenced strings) + C decompilation.

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressIterator;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.LinkedHashSet;
import java.util.Set;

public class InkEaterDecomp extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 2) { println("usage: InkEaterDecomp <outDir> <addr,addr,...>"); return; }
        File outDir = new File(a[0]);
        if (!outDir.exists() && !outDir.mkdirs()) { println("ERROR: cannot create " + outDir); return; }
        println("OUTDIR=" + outDir.getAbsolutePath());

        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        if (!di.openProgram(currentProgram)) { println("ERROR: decompiler open failed"); return; }

        int ok = 0, fail = 0;
        for (String raw : a[1].split(",")) {
            String s = raw.trim();
            if (s.length() == 0) continue;
            Address addr = toAddr(s);
            if (addr == null) { println("BADADDR " + s); fail++; continue; }
            Function f = getFunctionAt(addr);
            if (f == null) f = getFunctionContaining(addr);
            if (f == null) { println("NOFUNC " + addr); fail++; continue; }

            String ep = f.getEntryPoint().toString();
            StringBuilder hdr = new StringBuilder();
            hdr.append("// address: ").append(ep).append("\n");
            hdr.append("// name: ").append(f.getName()).append("\n");
            hdr.append("// namespace: ").append(f.getParentNamespace().getName(true)).append("\n");
            hdr.append("// signature: ").append(f.getPrototypeString(true, true)).append("\n");
            hdr.append("// body_size: ").append(f.getBody().getNumAddresses()).append("\n");

            hdr.append("// --- callers ---\n");
            for (Function c : f.getCallingFunctions(monitor)) {
                hdr.append("//   ").append(c.getEntryPoint()).append(" ").append(c.getName()).append("\n");
            }
            hdr.append("// --- callees ---\n");
            for (Function c : f.getCalledFunctions(monitor)) {
                hdr.append("//   ").append(c.getEntryPoint()).append(" ").append(c.getName()).append("\n");
            }

            hdr.append("// --- strings referenced ---\n");
            Set<String> strs = new LinkedHashSet<String>();
            ReferenceManager rm = currentProgram.getReferenceManager();
            AddressIterator it = f.getBody().getAddresses(true);
            while (it.hasNext()) {
                Reference[] refs = rm.getReferencesFrom(it.next());
                for (int i = 0; i < refs.length; i++) {
                    Data d = getDataAt(refs[i].getToAddress());
                    if (d != null && d.getValue() != null) {
                        String v = d.getValue().toString();
                        if (v.length() > 2) strs.add(refs[i].getToAddress() + "  \"" + v + "\"");
                    }
                }
            }
            if (strs.isEmpty()) hdr.append("//   (none)\n");
            else for (String v : strs) hdr.append("//   ").append(v).append("\n");

            DecompileResults res = di.decompileFunction(f, 120, monitor);
            String code = "// DECOMPILE FAILED";
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                code = res.getDecompiledFunction().getC();
                ok++;
            } else {
                if (res != null) code = code + ": " + res.getErrorMessage();
                fail++;
            }

            File out = new File(outDir, "decomp_" + ep.toLowerCase() + ".c");
            PrintWriter pw = new PrintWriter(new FileWriter(out));
            try {
                pw.print(hdr.toString());
                pw.println("// --- decompiled ---");
                pw.println(code);
            } finally {
                pw.close();
            }
            println("OK " + ep + " " + f.getName() + " -> " + out.getName());
        }
        di.dispose();
        println("DONE ok=" + ok + " fail=" + fail);
    }
}
