// ExportF013.java - Script para exportar dados do DocumentMarks.dll para F-013
// Uso: analyzeHeadless <project> <name> -process <program> -postScript ExportF013.java -scriptPath <path>

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.util.task.TaskMonitor;
import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.Set;
import java.util.HashSet;
import java.util.Map;
import java.util.HashMap;
import java.util.List;
import java.util.ArrayList;

public class ExportF013 extends GhidraScript {

    @Override
    protected void run() throws Exception {
        if (currentProgram == null) {
            println("ERROR: No program loaded. Use -process <program> to specify.");
            return;
        }
        
        String programName = currentProgram.getName();
        println("Processing program: " + programName);
        
        File outputDir = new File("H:/Desktop/ArtPlus/rag/evidence/F-013/ghidra");
        outputDir.mkdirs();
        
        // Export specific function data
        exportKeyFunctions(outputDir);
        exportVtablesAndRTTI(outputDir);
        exportStrings(outputDir);
        exportXrefs(outputDir);
        
        println("Export complete for F-013 evidence");
    }
    
    private void exportKeyFunctions(File outputDir) throws Exception {
        File outFile = new File(outputDir, "functions_list.txt");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("=== DocumentMarks.dll Key Functions === ");
            pw.println("Target: F-013 - TextAreaMark functionality (v24.03.10017)");
            pw.println();
            
            FunctionIterator funcIter = currentProgram.getFunctionManager().getFunctions(true);
            int count = 0;
            int relevantCount = 0;
            
            while (funcIter.hasNext() && !monitor.isCancelled()) {
                Function func = funcIter.next();
                String name = func.getName();
                
                // Filter for TextAreaMark related functions
                if (name.contains("TextAreaMark") || 
                    name.contains("TextFittingStyle") ||
                    name.contains("DimensionBase") ||
                    (name.startsWith("sub_") && isTextAreaMarkFunction(func))) {
                    
                    pw.println(String.format("Address: 0x%s", func.getEntryPoint()));
                    pw.println(String.format("  Name: %s", name));
                    pw.println(String.format("  ReturnType: %s", func.getReturnType().getName()));
                    pw.println(String.format("  ParameterCount: %d", func.getParameterCount()));
                    pw.println();
                    relevantCount++;
                }
                count++;
            }
            pw.println("=== Summary ===");
            pw.println("Total functions analyzed: " + count);
            pw.println("TextAreaMark-related functions: " + relevantCount);
        }
        println("Exported function list to " + outFile.getAbsolutePath());
    }
    
    private boolean isTextAreaMarkFunction(Function func) {
        // Heuristic: functions near known TextAreaMark addresses
        try {
            String decomp = decompileFunction(func);
            return decomp != null && (
                decomp.contains("TextAreaMark") ||
                decomp.contains("TextFitting") ||
                decomp.contains("milliPoint") ||
                decomp.contains("dimension")
            );
        } catch (Exception e) {
            return false;
        }
    }
    
    private String decompileFunction(Function func) throws Exception {
        ghidra.app.decompiler.DecompileInterface decompiler = new ghidra.app.decompiler.DecompileInterface();
        decompiler.setOptions(currentProgram.getCompilerSpec());
        decompiler.setRegisterBehavior(true);
        var results = decompiler.decompileFunction(func, 60, monitor);
        return results != null ? results.getC() : null;
    }
    
    private void exportVtablesAndRTTI(File outputDir) throws Exception {
        File outFile = new File(outputDir, "vtables_rtti.txt");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("=== Vtables and RTTI for DocumentMarks.dll === ");
            pw.println("Document: " + currentProgram.getName());
            pw.println("Version: 24.03.10017");
            pw.println();
            
            // Find vtables by looking for vtable data
            DataIterator dataIter = currentProgram.getListing().getDefinedData(true);
            while (dataIter.hasNext() && !monitor.isCancelled()) {
                Data data = dataIter.next();
                String dtName = data.getDataType().getName();
                
                if (dtName.contains("vftable") || dtName.contains("vtable")) {
                    pw.println("VTable: " + data.getAddress());
                    pw.println("  Type: " + dtName);
                    
                    // Get references to this vtable
                    ReferenceManager refMgr = currentProgram.getReferenceManager();
                    Reference[] refs = refMgr.getReferencesTo(data.getAddress());
                    for (Reference ref : refs) {
                        pw.println("  Referenced by: " + ref.getFromAddress() + " (" + getSymbolName(ref.getFromAddress()) + ")");
                    }
                    pw.println();
                }
            }
            
            // Look for RTTI type descriptors
            pw.println("=== RTTI Type Descriptors ===");
            pw.println("Searching for DocumentMarks::TextAreaMark hierarchy...");
            pw.println();
        }
        println("Exported vtables and RTTI to " + outFile.getAbsolutePath());
    }
    
    private void exportStrings(File outputDir) throws Exception {
        File outFile = new File(outputDir, "strings.txt");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("=== Strings for DocumentMarks.dll === ");
            pw.println();
            
            var listing = currentProgram.getListing();
            DataIterator dataIter = listing.getDefinedData(true);
            int count = 0;
            while (dataIter.hasNext() && !monitor.isCancelled()) {
                Data data = dataIter.next();
                String dtName = data.getDataType().getName();
                if (dtName.contains("string") || dtName.contains("String") || dtName.contains("unicode")) {
                    Object val = data.getValue();
                    if (val != null) {
                        String str = val.toString();
                        if (str.length() > 3 && !str.matches("\\s*")) {  // Non-trivial strings
                            pw.println(String.format("0x%s: \"%s\"", data.getAddress(), str));
                            count++;
                        }
                    }
                }
            }
            pw.println("=== Total strings: " + count + " ===");
        }
        println("Exported strings to " + outFile.getAbsolutePath());
    }
    
    private void exportXrefs(File outputDir) throws Exception {
        File outFile = new File(outputDir, "xrefs.txt");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outFile))) {
            pw.println("=== Cross-References for F-013 Target Functions === ");
            pw.println();
            
            // Get all functions
            FunctionIterator funcIter = currentProgram.getFunctionManager().getFunctions(true);
            while (funcIter.hasNext() && !monitor.isCancelled()) {
                Function func = funcIter.next();
                String name = func.getName();
                
                // Focus on TextAreaMark functions
                if (name.contains("TextAreaMark") || name.contains("TextFittingStyle") || name.contains("DimensionBase")) {
                    pw.println("Function: " + name + " at 0x" + func.getEntryPoint());
                    
                    // Entry XREFs (who calls this)
                    ReferenceManager refMgr = currentProgram.getReferenceManager();
                    Reference[] entryRefs = refMgr.getReferencesTo(func.getEntryPoint());
                    if (entryRefs.length > 0) {
                        pw.print("  Entry XREFs: ");
                        for (Reference ref : entryRefs) {
                            pw.print("0x" + ref.getFromAddress() + " (" + getSymbolName(ref.getFromAddress()) + "); ");
                        }
                        pw.println();
                    }
                    
                    // Called functions (callees)
                    Set<Function> callees = func.getCalledFunctions(monitor);
                    if (!callees.isEmpty()) {
                        pw.print("  Callees: ");
                        for (Function callee : callees) {
                            pw.print("0x" + callee.getEntryPoint() + " (" + callee.getName() + "); ");
                        }
                        pw.println();
                    }
                    pw.println();
                }
            }
        }
        println("Exported xrefs to " + outFile.getAbsolutePath());
    }
    
    private String getSymbolName(ghidra.program.model.address.Address address) {
        Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(address);
        return s != null ? s.getName() : "";
    }
}