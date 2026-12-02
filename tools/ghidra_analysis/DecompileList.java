// DecompileList.java - decompile a list of addresses from a file.
// Usage: -postScript DecompileList.java <outDir> <addrListFile>
// addrListFile: one address per line ("0x18001a2c0" or "18001a2c0"), optional comment after '#'.
// Writes <outDir>/decomp_<addr>.c with signature header + C, and <outDir>/decomp_index.txt

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.PrintWriter;

public class DecompileList extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            println("usage: DecompileList <outDir> <addrListFile>");
            return;
        }
        File outDir = new File(args[0]);
        outDir.mkdirs();
        DecompInterface di = new DecompInterface();
        di.toggleCCode(true);
        di.toggleSyntaxTree(true);
        di.setSimplificationStyle("decompile");
        if (!di.openProgram(currentProgram)) {
            println("ERROR: decompiler could not open program: " + di.getLastMessage());
            return;
        }

        try (BufferedReader br = new BufferedReader(new FileReader(args[1]));
             PrintWriter idx = new PrintWriter(new FileWriter(new File(outDir, "decomp_index.txt")))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String addrStr = line.split("#")[0].trim();
                if (!addrStr.startsWith("0x") && !addrStr.startsWith("0X")) addrStr = "0x" + addrStr;
                Address a = toAddr(addrStr);
                if (a == null) { println("bad address " + addrStr); continue; }
                Function f = getFunctionAt(a);
                if (f == null) f = getFunctionContaining(a);
                if (f == null) { println("no function at " + a); idx.println(a + ",-,NO_FUNCTION"); continue; }

                String sig;
                try { sig = f.getPrototypeString(true, true); }
                catch (Throwable t) { sig = f.getSignature().getPrototypeString(true); }

                DecompileResults res = di.decompileFunction(f, 180, monitor);
                String code = (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null)
                    ? res.getDecompiledFunction().getC()
                    : "// DECOMPILE FAILED: " + (res != null ? res.getErrorMessage() : "null result");

                String fname = String.format("decomp_%s.c", f.getEntryPoint().toString().toLowerCase());
                try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, fname)))) {
                    pw.println("// function: " + f.getName());
                    pw.println("// address: " + f.getEntryPoint());
                    pw.println("// signature: " + sig);
                    pw.println("// callers: " + callersOf(f));
                    pw.println("// callees: " + calleesOf(f));
                    pw.println();
                    pw.println(code);
                }
                idx.println(String.format("%s,%s,\"%s\",%s", f.getEntryPoint(), clean(f.getName()), clean(sig), fname));
                println("ok " + f.getEntryPoint() + " " + f.getName());
            }
        }
        di.dispose();
        println("DONE decompile");
    }

    private String callersOf(Function f) {
        StringBuilder sb = new StringBuilder();
        for (Function c : f.getCallingFunctions(monitor)) {
            if (sb.length() > 0) sb.append("; ");
            sb.append(c.getEntryPoint()).append(" ").append(c.getName());
        }
        return sb.toString();
    }

    private String calleesOf(Function f) {
        StringBuilder sb = new StringBuilder();
        for (Function c : f.getCalledFunctions(monitor)) {
            if (sb.length() > 0) sb.append("; ");
            sb.append(c.getEntryPoint()).append(" ").append(c.getName());
        }
        return sb.toString();
    }

    private String clean(String s) {
        if (s == null) return "";
        return s.replace("\"", "\"\"").replace("\n", " ").replace("\r", " ").replace(",", ";");
    }
}
