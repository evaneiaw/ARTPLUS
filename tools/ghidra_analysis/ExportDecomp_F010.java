// ExportDecomp_F010.java - Ghidra script to decompile key PDFObjectLayer.dll functions
// (printer marks, trapping, separations, DeviceN, tiling patterns, trapped flag).

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressFactory;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.util.task.TaskMonitor;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.*;

public class ExportDecomp_F010 extends GhidraScript {

    private static final String[] TARGETS = new String[] {
        "0x18001bf40", // GOAnnotPrinterMark ctor (dict)
        "0x18001bf80", // GOAnnotPrinterMark ctor (doc, rect)
        "0x18001a4a0", // GOAnnotMarkup ctor (dict)
        "0x18001a4e0", // GOAnnotMarkup ctor (doc, rect, buffer)
        "0x18001ca00", // GOAnnotTrapNet ctor (dict)
        "0x18001ca40", // GOAnnotTrapNet ctor (doc, rect)
        "0x1800f4ce0", // GOSeparationSpace ctor
        "0x1800f4d60", // ~GOSeparationSpace
        "0x180054890", // GODeviceNSpace ctor
        "0x1800548e0", // GODeviceNSpace ctor (clone)
        "0x1800323b0", // GOColoredTilingColorSpace ctor (clone)
        "0x180032400", // GOColoredTilingColorSpace ctor (array)
        "0x180032450", // GOColoredTilingColorSpace ctor (pattern)
        "0x18012ba30", // GOUncoloredTilingColorSpace ctor (clone)
        "0x18012ba80", // GOUncoloredTilingColorSpace ctor (array)
        "0x18012bae0", // GOUncoloredTilingColorSpace ctor (pattern)
        "0x180033530", // GOColorSpaceResource ctor (clone)
        "0x1800335d0", // GOColorSpaceResource ctor (doc)
        "0x180062ee0", // GODocument::GetTrappedFlag
        "0x180069de0", // GODocument::SetTrappedFlag
        "0x18005fd00", // GODocument::GetInfoDictTrappedFlag (enum)
        "0x18005fd70"  // GODocument::GetInfoDictTrappedFlag (bool out)
    };

    @Override
    protected void run() throws Exception {
        // Fixed output for F-010 evidence; independent of program name
        File outputDir = new File("H:/Desktop/ArtPlus/rag/evidence/F-010/ghidra/decompiled");
        outputDir.mkdirs();

        DecompInterface decomp = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        decomp.setOptions(opts);
        decomp.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager refManager = currentProgram.getReferenceManager();
        AddressFactory af = currentProgram.getAddressFactory();

        for (String t : TARGETS) {
            Address addr = af.getAddress(t);
            Function func = fm.getFunctionAt(addr);
            if (func == null) {
                func = fm.getFunctionContaining(addr);
            }
            if (func == null) {
                println("Function not found at " + t);
                continue;
            }

            DecompileResults res = decomp.decompileFunction(func, 120, monitor);
            String code = "";
            if (res != null && res.decompileCompleted()) {
                code = res.getDecompiledFunction().getC();
            } else {
                code = "// DECOMPILE FAILED: " + (res != null ? res.getErrorMessage() : "null");
            }

            List<String> callers = new ArrayList<>();
            ReferenceIterator ri = refManager.getReferencesTo(addr);
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                String cname = (caller != null) ? caller.getName() + " @ " + caller.getEntryPoint() : "unknown";
                callers.add(r.getFromAddress() + " -> " + cname + " (" + r.getReferenceType() + ")");
            }

            List<String> callees = new ArrayList<>();
            try {
                Set<Function> called = func.getCalledFunctions(monitor);
                for (Function c : called) {
                    callees.add(c.getEntryPoint() + " " + c.getName());
                }
            } catch (Exception e) {
                callees.add("ERROR: " + e.getMessage());
            }

            List<String> strs = new ArrayList<>();
            Set<String> seen = new HashSet<>();
            InstructionIterator ii = currentProgram.getListing().getInstructions(func.getBody(), true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                Reference[] refs = refManager.getReferencesFrom(ins.getAddress());
                for (Reference r : refs) {
                    Address to = r.getToAddress();
                    Data data = currentProgram.getListing().getDataAt(to);
                    if (data != null) {
                        Object val = data.getValue();
                        if (val != null) {
                            String s = val.toString();
                            if (s.length() >= 3 && !seen.contains(s)) {
                                seen.add(s);
                                strs.add(to + " : " + s);
                            }
                        }
                    }
                }
            }

            String safeName = func.getName().replaceAll("[^A-Za-z0-9_]", "_");
            File outFile = new File(outputDir, String.format("%s__%s.md", safeName, addr.toString()));
            try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
                pw.println("modulo: PDFObjectLayer.dll");
                pw.println("versao: 24.03.10017");
                pw.println("funcao: " + addr);
                pw.println("nome: " + func.getName());
                pw.println("assinatura: " + func.getSignature().getPrototypeString());
                pw.println("parametros: " + func.getParameterCount());
                pw.println("retorno: " + func.getReturnType().getName());
                pw.println();
                pw.println("## Callers (xrefs de entrada)");
                if (callers.isEmpty()) pw.println("(nenhum)");
                for (String c : callers) pw.println("- " + c);
                pw.println();
                pw.println("## Callees (xrefs de saida)");
                if (callees.isEmpty()) pw.println("(nenhum)");
                for (String c : callees) pw.println("- " + c);
                pw.println();
                pw.println("## Strings referenciadas");
                if (strs.isEmpty()) pw.println("(nenhuma)");
                for (String s : strs) pw.println("- " + s);
                pw.println();
                pw.println("## Pseudocodigo (Ghidra Decompiler)");
                pw.println("```c");
                pw.println(code);
                pw.println("```");
            }
            println("Exported " + func.getName() + " @ " + addr + " -> " + outFile.getAbsolutePath());
        }

        decomp.dispose();
        println("Decompile export complete.");
    }
}
