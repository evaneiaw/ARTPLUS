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
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class DecompileF011 extends GhidraScript {

    private static final String[] TARGETS = new String[] {
        "0x1800097e0", // __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__
        "0x18000a8b0", // AutomationEngineModule ctor
        "0x18000b2e0", // ~AutomationEngineModule
        "0x18000b5c0", // vbase destructor
        "0x18000b880", // Create
        "0x18000bb30", // GetName
        "0x18000bbb0", // RegisterWorkflowCategory
        "0x180014310", // Connect (2-param)
        "0x1800143c0", // Connect (4-param)
        "0x180065b30", // SyncResources
        "0x180065c50", // LoadWorkflowVariables
        "0x180065d60", // SetJobID
        "0x180065dd0", // SetTaskID
        "0x1800666a0", // GetWorkflowParameters
        "0x180066700"  // GetWorkflows
    };

    @Override
    protected void run() throws Exception {
        File outDir = new File("H:/Desktop/ArtPlus/rag/evidence/F-011/ghidra/raw/decompiled");
        outDir.mkdirs();

        DecompInterface decomp = new DecompInterface();
        decomp.setOptions(new DecompileOptions());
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
            File outFile = new File(outDir, String.format("%s__%s.md", safeName, addr.toString()));
            try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
                pw.println("modulo: DocumentAutomationEngine.dll");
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
