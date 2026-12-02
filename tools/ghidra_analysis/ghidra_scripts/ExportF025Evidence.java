// ExportF025Evidence.java
// Ghidra 12.2 headless post-script.
// Dumps function evidence for F-025 Trim Marks (0x18001A2C0) from DocumentMarks.dll v24.03.10017.
// Usage:
//   analyzeHeadless <proj> ArtProPlus -process DocumentMarks.dll -noanalysis \
//     -scriptPath "H:\Desktop\ArtPlus\tools\ghidra_analysis\ghidra_scripts" \
//     -postScript ExportF025Evidence.java "H:\Desktop\ArtPlus\rag\evidence\F-025\ghidra" 0x18001A2C0

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileOutputStream;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Set;

public class ExportF025Evidence extends GhidraScript {

    private PrintWriter out;
    private File outDir;
    private DecompInterface ifc;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            println("ERROR: Usage: <outDir> <address> [<address> ...]");
            return;
        }

        outDir = new File(args[0]);
        outDir.mkdirs();
        ifc = new DecompInterface();
        if (!ifc.openProgram(currentProgram)) {
            println("ERROR: could not open program in decompiler");
            return;
        }

        // Export general program info
        exportProgramInfo();

        // Process each address
        for (int i = 1; i < args.length; i++) {
            String hex = args[i].startsWith("0x") || args[i].startsWith("0X") ? args[i].substring(2) : args[i];
            Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(hex);
            processAddress(addr);
        }

        ifc.close();
        println("F-025 evidence export complete to " + outDir.getAbsolutePath());
    }

    private void exportProgramInfo() throws Exception {
        File infoFile = new File(outDir, "program_info.txt");
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(infoFile), StandardCharsets.UTF_8))) {
            pw.println("Program: " + currentProgram.getName());
            pw.println("SHA-256: " + getProgramSHA256());
            pw.println("Image Base: " + currentProgram.getImageBase());
            pw.println("Compiler: " + currentProgram.getCompilerSpec().getCompilerSpecID());
            pw.println("Language: " + currentProgram.getLanguage().toString());
        }
    }

    private String getProgramSHA256() {
        try {
            File binFile = new File(currentProgram.getExecutablePath());
            if (binFile.exists()) {
                java.security.MessageDigest md = java.security.MessageDigest.getInstance("SHA-256");
                byte[] bytes = java.nio.file.Files.readAllBytes(binFile.toPath());
                byte[] hash = md.digest(bytes);
                StringBuilder sb = new StringBuilder();
                for (byte b : hash) sb.append(String.format("%02x", b));
                return sb.toString();
            }
        } catch (Exception e) {
            // ignore
        }
        return "unknown";
    }

    private void processAddress(Address addr) throws Exception {
        Function fn = getFunctionAt(addr);
        if (fn == null) {
            fn = getFunctionContaining(addr);
        }
        if (fn == null) {
            println("NO FUNCTION at " + addr);
            return;
        }

        String fnName = fn.getName(true);
        Address entry = fn.getEntryPoint();
        String safeName = fnName.replaceAll("[^A-Za-z0-9_.]", "_");
        File outFile = new File(outDir, entry.toString().replace(":", "_") + "__" + safeName + ".md");

        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outFile), StandardCharsets.UTF_8))) {
            pw.println("# " + fnName + " (" + entry + ")");
            pw.println();
            pw.println("**Address:** " + entry);
            pw.println("**Signature:** " + fn.getSignature().getPrototypeString());
            pw.println("**Size:** " + fn.getBody().getNumAddresses() + " bytes");
            pw.println("**Calling Convention:** " + fn.getCallingConventionName());
            pw.println();

            // Decompile
            DecompileResults res = ifc.decompileFunction(fn, 120, monitor);
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                pw.println("## Decompiled");
                pw.println("```c");
                pw.println(res.getDecompiledFunction().getC());
                pw.println("```");
                pw.println();
            } else {
                pw.println("## Decompiled");
                pw.println("*Decompilation failed: " + (res != null ? res.getErrorMessage() : "null") + "*");
                pw.println();
            }

            // Callers
            pw.println("## Callers");
            Set<String> callers = new LinkedHashSet<>();
            ReferenceIterator refIt = currentProgram.getReferenceManager().getReferencesTo(entry);
            while (refIt.hasNext()) {
                Reference ref = refIt.next();
                Function callerFn = getFunctionContaining(ref.getFromAddress());
                if (callerFn != null) {
                    callers.add(callerFn.getEntryPoint() + " " + callerFn.getName(true));
                } else {
                    callers.add(ref.getFromAddress() + " (unknown)");
                }
            }
            if (callers.isEmpty()) {
                pw.println("*None found*");
            } else {
                for (String c : callers) pw.println("- " + c);
            }
            pw.println();

            // Callees
            pw.println("## Callees");
            Set<String> callees = new LinkedHashSet<>();
            Listing listing = currentProgram.getListing();
            InstructionIterator instIt = listing.getInstructions(fn.getBody(), true);
            while (instIt.hasNext()) {
                Instruction inst = instIt.next();
                Reference[] refs = inst.getReferencesFrom();
                for (Reference ref : refs) {
                    if (ref.getReferenceType().isCall()) {
                        Function calleeFn = getFunctionAt(ref.getToAddress());
                        if (calleeFn != null) {
                            callees.add(calleeFn.getEntryPoint() + " " + calleeFn.getName(true));
                        } else {
                            callees.add(ref.getToAddress() + " (unknown)");
                        }
                    }
                }
            }
            if (callees.isEmpty()) {
                pw.println("*None found*");
            } else {
                for (String c : callees) pw.println("- " + c);
            }
            pw.println();

            // Referenced strings
            pw.println("## Referenced Strings");
            Set<String> strings = new LinkedHashSet<>();
            Memory memory = currentProgram.getMemory();
            instIt = listing.getInstructions(fn.getBody(), true);
            while (instIt.hasNext()) {
                Instruction inst = instIt.next();
                Reference[] refs = inst.getReferencesFrom();
                for (Reference ref : refs) {
                    if (ref.getReferenceType().isRead()) {
                        try {
                            Data data = getDataAt(ref.getToAddress());
                            if (data != null && data.isString()) {
                                String val = data.getValue().toString();
                                if (val.length() >= 3) strings.add(val);
                            }
                        } catch (Exception e) {
                            // ignore
                        }
                    }
                }
            }
            if (strings.isEmpty()) {
                pw.println("*None found*");
            } else {
                for (String s : strings) pw.println("- " + s);
            }
            pw.println();

            // Xrefs from
            pw.println("## XRefs From (all types)");
            Set<String> xrefsFrom = new LinkedHashSet<>();
            refIt = currentProgram.getReferenceManager().getReferencesFrom(fn.getBody().getMinAddress(), fn.getBody().getMaxAddress());
            while (refIt.hasNext()) {
                Reference ref = refIt.next();
                xrefsFrom.add(ref.getFromAddress() + " -> " + ref.getToAddress() + " (" + ref.getReferenceType() + ")");
            }
            if (xrefsFrom.isEmpty()) {
                pw.println("*None found*");
            } else {
                for (String x : xrefsFrom) pw.println("- " + x);
            }
            pw.println();

            // Xrefs to
            pw.println("## XRefs To (all types)");
            Set<String> xrefsTo = new LinkedHashSet<>();
            refIt = currentProgram.getReferenceManager().getReferencesTo(entry);
            while (refIt.hasNext()) {
                Reference ref = refIt.next();
                xrefsTo.add(ref.getFromAddress() + " -> " + ref.getToAddress() + " (" + ref.getReferenceType() + ")");
            }
            if (xrefsTo.isEmpty()) {
                pw.println("*None found*");
            } else {
                for (String x : xrefsTo) pw.println("- " + x);
            }
        }

        println("Exported: " + outFile.getAbsolutePath());
    }
}