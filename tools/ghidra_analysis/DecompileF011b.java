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

public class DecompileF011b extends GhidraScript {

    private static final String[] TARGETS = new String[] {
        "0x180012c80", // GetJobBarcodeProperties
        "0x180012ca0", // GetProductBarcodeProperties
        "0x1800143f0", // Disconnect
        "0x180014400", // GetAuthenticationMethods
        "0x180014420", // GetMyWorkspaceSettings
        "0x180014460", // GetServerVersion
        "0x1800144a0", // SetCallbackOnConnectionLost
        "0x180053f00", // AESyncDirectory
        "0x180053fa0", // DataCenterLinkExists
        "0x180054210", // IsLinkUpToDate
        "0x1800542b0", // MapDataCenterURIToPath
        "0x1800546f0", // MapPathToDataCenterURI
        "0x180054de0", // SyncURIFromServer
        "0x18005fc10", // GetJobInks
        "0x18005fc70", // GetJobParameters
        "0x18005fd20", // GetServerURIForPath
        "0x18005fdf0", // HasServerURIMapping
        "0x1800618a0", // AddPrintingMethod
        "0x1800618d0", // GetPrintingMethods
        "0x180061920", // RefreshPrintingMethods
        "0x180061940", // RemovePrintingMethod
        "0x180065a40", // IsResourceUpToDate
        "0x180065b90", // GetDotGainCurves
        "0x180065be0", // GetDotShapes
        "0x180065ce0"  // RefreshSmartNames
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
                String cname = (caller != null) ? caller.getName() + " @ " + caller.getEntryPoint()
                                               : "DATA/IAT reference (no containing function)";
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
        println("DecompileF011b export complete.");
    }
}
