// DecompileRange.java - disassemble a range, create a function at the start and decompile it.
// Usage: -process <prog> -noanalysis -scriptPath <dir> -postScript DecompileRange.java 0x18048f1e0 0x18048f51c
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class DecompileRange extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            println("ERROR: need start and end addresses");
            return;
        }
        Address start = toAddr(args[0]);
        Address end = toAddr(args[1]);
        Address cur = start;
        while (cur.compareTo(end) <= 0) {
            boolean ok = disassemble(cur);
            if (!ok) {
                cur = cur.add(1);
                continue;
            }
            Instruction ins = getInstructionAt(cur);
            if (ins == null) {
                cur = cur.add(1);
            } else {
                cur = cur.add(ins.getLength());
            }
        }

        Function fn = getFunctionAt(start);
        if (fn == null) {
            fn = createFunction(start, null);
        }
        if (fn == null) {
            println("NO FUNCTION at " + start);
            return;
        }

        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        DecompileResults res = ifc.decompileFunction(fn, 180, monitor);
        if (res == null || !res.decompileCompleted() || res.getDecompiledFunction() == null) {
            println("DECOMPILE FAILED: " + (res == null ? "null" : res.getErrorMessage()));
            return;
        }

        File outDir = new File("H:/Desktop/ArtPlus/rag/ghidra/exports/" + currentProgram.getName() + "/decompiled_range");
        outDir.mkdirs();
        File out = new File(outDir, fn.getEntryPoint().toString().replace(":", "_") + "__" + fn.getName().replaceAll("[^A-Za-z0-9_.]", "_") + ".c");
        try (PrintWriter pw = new PrintWriter(new FileWriter(out))) {
            pw.println("// " + currentProgram.getName() + " " + fn.getEntryPoint() + " " + fn.getName(true));
            pw.println("// signature: " + fn.getSignature().getPrototypeString());
            pw.println(res.getDecompiledFunction().getC());
        }
        println("WROTE " + out.getAbsolutePath());
        ifc.dispose();
    }
}
