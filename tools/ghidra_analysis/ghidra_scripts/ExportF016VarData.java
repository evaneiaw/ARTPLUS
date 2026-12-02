// ExportF016VarData.java
// Ghidra 12.2 headless post-script for F-016 (DocumentVariableData.dll, v24.03.10017).
// Dumps identity (image base, sections, function/symbol counts), RTTI class names,
// keyword strings + owning functions, and per-function evidence .md files.
//
// Usage:
//   analyzeHeadless <proj> DocumentVariableData_v240 -import <dll> -overwrite \
//     -scriptPath "H:\Desktop\ArtPlus\tools\ghidra_analysis\ghidra_scripts" \
//     -postScript ExportF016VarData.java "H:\Desktop\ArtPlus\rag\evidence\F-016\ghidra" [maxFuncs]

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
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
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class ExportF016VarData extends GhidraScript {

    private static final String[] KEYWORDS = {
        "VariableData_AreaText", "VariableData_Barcode", "Variable Data Database",
        "DocumentVariableData.Variable", ".VariableFillColor", ".VariableStrokeColor",
        ".VariableColorSeparationInfo", ".ChangeTracker", "VariableBased", "VariableRules",
        "VariableName", "Variable"
    };

    private static final String VERSION = "24.03.10017";
    private static final String MODULE = "DocumentVariableData.dll";

    private File outDir;
    private DecompInterface ifc;
    private PrintWriter stringsOut;
    private final Map<Address, Set<String>> funcKeywords = new LinkedHashMap<>();
    private final List<Address> rttiAddrs = new ArrayList<>();
    private final List<String> rttiNames = new ArrayList<>();

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            println("ERROR: usage: <outDir> [maxFuncs]");
            return;
        }
        outDir = new File(args[0]);
        outDir.mkdirs();
        boolean addrsMode = args.length > 1 && args[1].equalsIgnoreCase("ADDRS");
        int maxFuncs = (!addrsMode && args.length > 1) ? Integer.parseInt(args[1]) : 30;

        ifc = new DecompInterface();
        ifc.toggleCCode(true);
        ifc.setSimplificationStyle("decompile");
        if (!ifc.openProgram(currentProgram)) {
            println("ERROR: decompiler could not open program");
            return;
        }

        exportIdentity();
        if (addrsMode) {
            exportAddrs(args);
            ifc.dispose();
            println("F-016 ADDRS export complete -> " + outDir.getAbsolutePath());
            return;
        }
        scanRtti();
        scanStrings();
        collectNameMatches();
        exportFunctions(maxFuncs);

        ifc.dispose();
        println("F-016 export complete -> " + outDir.getAbsolutePath());
    }

    // ---------------------------------------------------------------- identity

    private void exportIdentity() throws Exception {
        File f = new File(outDir, "program_info.txt");
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(f), StandardCharsets.UTF_8))) {
            pw.println("Program: " + currentProgram.getName());
            pw.println("ExecutablePath: " + currentProgram.getExecutablePath());
            pw.println("ExecutableFormat: " + currentProgram.getExecutableFormat());
            pw.println("ImageBase: " + currentProgram.getImageBase());
            pw.println("Language: " + currentProgram.getLanguage().getLanguageID());
            pw.println("CompilerSpec: " + currentProgram.getCompilerSpec().getCompilerSpecID());
            pw.println("PointerSize: " + currentProgram.getDefaultPointerSize());
            pw.println();
            pw.println("Sections:");
            for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
                pw.println(String.format("  %-10s %s size=0x%X exec=%s write=%s initialized=%s",
                    b.getName(), b.getStart(), b.getSize(), b.isExecute(), b.isWrite(), b.isInitialized()));
            }
            int funcs = currentProgram.getFunctionManager().getFunctionCount();
            int syms = 0;
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext()) { si.next(); syms++; }
            pw.println();
            pw.println("FunctionCount: " + funcs);
            pw.println("SymbolCount(all): " + syms);
            pw.println("DataTypeCount: " + currentProgram.getDataTypeManager().getDataTypeCount(true));
        }
        println("identity written");
    }

    // ------------------------------------------------------------------- RTTI

    private void scanRtti() throws Exception {
        Memory mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.isInitialized() || b.isExecute()) continue;
            long size = b.getSize();
            if (size > 4L * 1024 * 1024) continue;
            byte[] buf = new byte[(int) size];
            int read = mem.getBytes(b.getStart(), buf);
            int i = 0;
            while (i + 4 < read) {
                if (buf[i] == '.' && buf[i + 1] == '?' && buf[i + 2] == 'A' && buf[i + 3] == 'V') {
                    int j = i;
                    StringBuilder sb = new StringBuilder();
                    while (j < read && buf[j] != 0 && sb.length() < 400) {
                        char c = (char) (buf[j] & 0xFF);
                        if (c < 0x20 || c > 0x7E) break;
                        sb.append(c);
                        j++;
                    }
                    if (sb.length() > 6) {
                        rttiAddrs.add(b.getStart().add(i));
                        rttiNames.add(sb.toString());
                    }
                    i = j;
                }
                i++;
            }
        }
        File f = new File(outDir, "rtti_classes.txt");
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(f), StandardCharsets.UTF_8))) {
            for (int k = 0; k < rttiAddrs.size(); k++) {
                pw.println(rttiAddrs.get(k) + "\t" + rttiNames.get(k));
            }
        }
        println("rtti classes found: " + rttiAddrs.size());
    }

    // ---------------------------------------------------------------- strings

    private void scanStrings() throws Exception {
        File f = new File(outDir, "strings_keywords.txt");
        stringsOut = new PrintWriter(new OutputStreamWriter(new FileOutputStream(f), StandardCharsets.UTF_8));
        stringsOut.println("# addr\tkeyword\tvalue\trefFunctions");
        Listing listing = currentProgram.getListing();
        DataIterator it = listing.getDefinedData(true);
        int hits = 0;
        while (it.hasNext() && !monitor.isCancelled()) {
            Data d = it.next();
            if (!d.hasStringValue()) continue;
            Object v = d.getValue();
            if (v == null) continue;
            String s = v.toString();
            if (s.length() < 4 || s.length() > 300) continue;
            String kw = matchKeyword(s);
            if (kw == null) continue;
            hits++;
            StringBuilder refs = new StringBuilder();
            Set<Address> owners = new LinkedHashSet<>();
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(d.getAddress());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Address from = r.getFromAddress();
                Function fn = listing.getFunctionContaining(from);
                if (fn != null) owners.add(fn.getEntryPoint());
                refs.append(from).append(";");
            }
            for (Address own : owners) {
                funcKeywords.computeIfAbsent(own, k -> new LinkedHashSet<>()).add(kw);
            }
            stringsOut.println(d.getAddress() + "\t" + kw + "\t" + s + "\t" + refs);
        }
        stringsOut.close();
        println("keyword strings: " + hits + ", owning functions: " + funcKeywords.size());
    }

    private String matchKeyword(String s) {
        for (String kw : KEYWORDS) {
            if (s.contains(kw)) return kw;
        }
        return null;
    }

    // -------------------------------------------------- name-based candidates

    private void collectNameMatches() {
        // Holder/noise names are skipped so evidence stays about real API surface.
        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        while (fi.hasNext() && !monitor.isCancelled()) {
            Function fn = fi.next();
            String n = fn.getName();
            String lname = n.toLowerCase();
            if (!(lname.contains("variable") || lname.contains("areatext") || lname.contains("barcode")
                    || lname.contains("changetracker") || lname.contains("database"))) {
                continue;
            }
            funcKeywords.computeIfAbsent(fn.getEntryPoint(), k -> new LinkedHashSet<>()).add("name:" + n);
        }
        println("candidate functions (strings+names): " + funcKeywords.size());
    }

    // -------------------------------------------------------------- functions

    private void exportFunctions(int maxFuncs) throws Exception {
        List<Address> addrs = new ArrayList<>(funcKeywords.keySet());
        // Rank: demangled/named symbols and keyword count first, then address.
        final Map<Address, Integer> score = new LinkedHashMap<>();
        for (Address a : addrs) {
            int s = funcKeywords.get(a).size();
            Function fn = currentProgram.getFunctionManager().getFunctionAt(a);
            if (fn != null && isMeaningfulName(fn.getName())) s += 5;
            score.put(a, s);
        }
        Collections.sort(addrs, new Comparator<Address>() {
            public int compare(Address a, Address b) {
                int c = Integer.compare(score.get(b), score.get(a));
                return c != 0 ? c : a.compareTo(b);
            }
        });
        int n = Math.min(maxFuncs, addrs.size());
        File rawDir = new File(outDir, "raw");
        rawDir.mkdirs();
        List<String> ids = new ArrayList<>();
        StringBuilder indexRows = new StringBuilder();
        for (int i = 0; i < n; i++) {
            Address a = addrs.get(i);
            Function fn = currentProgram.getFunctionManager().getFunctionAt(a);
            if (fn == null) continue;
            String name = fn.getName();
            boolean meaningful = isMeaningfulName(name);
            String safe = name.replaceAll("[^A-Za-z0-9_\\-]", "_");
            String addrTxt = "0x" + a.toString().toUpperCase();
            String fileName = "DocumentVariableData__" + addrTxt + ".md";

            StringBuilder sb = new StringBuilder();
            sb.append("---\n");
            sb.append("modulo: ").append(MODULE).append("\n");
            sb.append("versao: ").append(VERSION).append("\n");
            sb.append("endereco: ").append(addrTxt).append("\n");
            sb.append("nome: ").append(name).append("\n");
            sb.append("confianca: ").append(meaningful ? "media" : "baixa").append("\n");
            sb.append("xrefs: ").append(xrefsInline(a)).append("\n");
            sb.append("strings: ").append(stringsInline2(fn, a)).append("\n");
            sb.append("---\n\n");
            sb.append("# ").append(name).append(" @ ").append(addrTxt).append("\n\n");
            sb.append("## Identidade\n\n");
            sb.append("- modulo: `").append(MODULE).append("` (v").append(VERSION).append(")\n");
            sb.append("- endereco: `").append(addrTxt).append("`\n");
            sb.append("- nome Ghidra: `").append(name).append("`\n");
            sb.append("- assinatura: `").append(fn.getPrototypeString(false, false)).append("`\n");
            sb.append("- simbolo original: ").append(meaningful ? "sim (nome resolvido)" : "nao (FUN_/thunk gerado)").append("\n");
            sb.append("- tamanho: ").append(fn.getBody().getNumAddresses()).append(" bytes\n");
            sb.append("- thunk: ").append(fn.isThunk()).append("\n");
            sb.append("- chamadas ao decompilador: ").append("DecompInterface/decompile").append("\n\n");
            sb.append("## Xrefs de entrada\n\n");
            sb.append(xrefsIn(a)).append("\n\n");
            sb.append("## Xrefs de saida (chamadas)\n\n");
            sb.append(xrefsOut(fn)).append("\n\n");
            sb.append("## Strings associadas\n\n");
            sb.append(stringsDetail(a)).append("\n\n");
            sb.append("## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)\n\n");
            sb.append("```c\n");
            sb.append(decompile(fn));
            sb.append("\n```\n");
            sb.append("\n## Interpretacao (inferencia)\n\n");
            sb.append(inferNote(name, funcKeywords.get(a))).append("\n");

            File outFile = new File(outDir, fileName);
            try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outFile), StandardCharsets.UTF_8))) {
                pw.print(sb.toString());
            }
            File rawFile = new File(rawDir, a.toString() + "_" + safe + ".c");
            try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(rawFile), StandardCharsets.UTF_8))) {
                pw.print(decompile(fn));
            }
            ids.add("GHIDRA-DocumentVariableData-" + addrTxt);
            indexRows.append("| `").append(addrTxt).append("` | `").append(name).append("` | GHIDRA-DocumentVariableData-")
                    .append(addrTxt).append(" | `").append(fileName).append("` | ")
                    .append(meaningful ? "media" : "baixa").append(" | ")
                    .append(inferShort(name, funcKeywords.get(a))).append(" |\n");
            println("evidence: " + fileName + " (" + name + ")");
        }
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(new File(outDir, "ids.txt")), StandardCharsets.UTF_8))) {
            for (String id : ids) pw.println(id);
        }
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(new File(outDir, "index_rows.md")), StandardCharsets.UTF_8))) {
            pw.print(indexRows);
        }
        println("evidence files written: " + ids.size());
    }

    private boolean isMeaningfulName(String n) {
        return !(n.startsWith("FUN_") || n.startsWith("thunk_FUN_") || n.startsWith("sub_")
                || n.startsWith("LAB_") || n.startsWith("Ordinal_") || n.equals("entry") || n.startsWith("Unwind"));
    }

    private String decompile(Function fn) {
        try {
            DecompileResults res = ifc.decompileFunction(fn, 120, monitor);
            if (res == null || !res.decompileCompleted()) {
                return "// decompile failed: " + (res == null ? "null" : res.getErrorMessage());
            }
            return res.getDecompiledFunction().getC();
        } catch (Exception e) {
            return "// decompile exception: " + e;
        }
    }

    private List<Address> callers(Address a) {
        List<Address> out = new ArrayList<>();
        ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
        while (ri.hasNext()) {
            Reference r = ri.next();
            Function fn = currentProgram.getListing().getFunctionContaining(r.getFromAddress());
            if (fn != null && !out.contains(fn.getEntryPoint())) out.add(fn.getEntryPoint());
        }
        return out;
    }

    private String xrefsIn(Address a) {
        List<Address> c = callers(a);
        if (c.isEmpty()) return "(nenhum chamador interno; provavel export/vtable)";
        StringBuilder sb = new StringBuilder();
        for (Address x : c) {
            Function fn = currentProgram.getFunctionManager().getFunctionAt(x);
            sb.append("- `").append(x).append("` `").append(fn == null ? "?" : fn.getName()).append("`\n");
        }
        return sb.toString();
    }

    private String xrefsInline(Address a) {
        List<Address> c = callers(a);
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < c.size(); i++) {
            if (i > 0) sb.append(", ");
            sb.append(c.get(i));
        }
        return sb.append("]").toString();
    }

    private String xrefsOut(Function fn) {
        Set<Address> targets = new LinkedHashSet<>();
        InstructionIterator ii = currentProgram.getListing().getInstructions(fn.getBody(), true);
        while (ii.hasNext()) {
            Instruction ins = ii.next();
            if (!ins.getFlowType().isCall()) continue;
            for (Address t : ins.getFlows()) {
                targets.add(t);
            }
        }
        if (targets.isEmpty()) return "(nenhuma chamada direta)";
        StringBuilder sb = new StringBuilder();
        int guard = 0;
        for (Address t : targets) {
            Function f2 = currentProgram.getFunctionManager().getFunctionAt(t);
            sb.append("- `").append(t).append("` `").append(f2 == null ? "?" : f2.getName()).append("`\n");
            if (++guard > 30) { sb.append("- ...\n"); break; }
        }
        return sb.toString();
    }

    private String stringsInline2(Function fn, Address a) {
        Set<String> seen = new LinkedHashSet<>(docStrings(fn));
        Set<String> kws = funcKeywords.get(a);
        if (kws != null) for (String k : kws) if (!k.startsWith("name:")) seen.add(k);
        StringBuilder sb = new StringBuilder("[");
        int i = 0;
        for (String s : seen) {
            if (i++ > 0) sb.append(", ");
            sb.append("\"").append(s.replace("\"", "'")).append("\"");
        }
        return sb.append("]").toString();
    }

    private String stringsInline(Address a) {
        Set<String> kws = funcKeywords.get(a);
        StringBuilder sb = new StringBuilder("[");
        if (kws != null) {
            int i = 0;
            for (String k : kws) {
                if (i++ > 0) sb.append(", ");
                sb.append("\"").append(k).append("\"");
            }
        }
        return sb.append("]").toString();
    }

    private String stringsDetail(Address a) {
        Set<String> kws = funcKeywords.get(a);
        if (kws == null || kws.isEmpty()) return "(nenhuma string-chave referenciada diretamente)";
        StringBuilder sb = new StringBuilder();
        sb.append("- palavras-chave: ");
        int i = 0;
        for (String k : kws) { if (i++ > 0) sb.append(", "); sb.append("`").append(k).append("`"); }
        sb.append("\n");
        return sb.toString();
    }

    private String inferShort(String name, Set<String> kws) {
        String s = name;
        if (s.contains("AreaText")) return "AreaText binding";
        if (s.contains("Barcode")) return "Barcode binding";
        if (s.contains("FillColor")) return "VariableFillColor binding";
        if (s.contains("StrokeColor")) return "VariableStrokeColor binding";
        if (s.contains("ColorSeparation")) return "VariableColorSeparationInfo binding";
        if (s.contains("ChangeTracker")) return "ChangeTracker";
        if (s.contains("Rules")) return "VariableRules";
        if (s.contains("Database")) return "Variable Data Database";
        if (kws != null && kws.contains("VariableName")) return "Variable name handling";
        if (s.contains("Variable")) return "nucleo Variable";
        return "candidato (nao classificado)";
    }

    private String inferNote(String name, Set<String> kws) {        StringBuilder sb = new StringBuilder();
        sb.append("Classificacao automatica por nome/strings; revisar antes de virar spec.\n\n");
        sb.append("- nome: `").append(name).append("`\n");
        if (kws != null) {
            sb.append("- evidencias textuais: ");
            int i = 0;
            for (String k : kws) { if (i++ > 0) sb.append(", "); sb.append("`").append(k).append("`"); }
            sb.append("\n");
        }
        sb.append("- leitura sugerida: ").append(inferShort(name, kws)).append("\n");
        if (!isMeaningfulName(name)) {
            sb.append("- ATENCAO: simbolo nao resolvido (FUN_/thunk). Comportamento exato e inferencia.\n");
        }
        return sb.toString();
    }

    // ---------------------------------------------------- explicit-address mode

    private void exportAddrs(String[] args) throws Exception {
        Listing listing = currentProgram.getListing();
        for (int i = 2; i < args.length; i++) {
            String hex = args[i].startsWith("0x") || args[i].startsWith("0X") ? args[i].substring(2) : args[i];
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(hex);
            Function fn = currentProgram.getFunctionManager().getFunctionAt(a);
            if (fn == null) {
                println("MISS: no function at " + args[i]);
                continue;
            }
            String name = fn.getName();
            boolean meaningful = isMeaningfulName(name);
            String addrTxt = "0x" + a.toString().toUpperCase();
            String fileName = "DocumentVariableData__" + addrTxt + ".md";
            List<String> strs = docStrings(fn);
            StringBuilder sb = new StringBuilder();
            sb.append("---\n");
            sb.append("modulo: ").append(MODULE).append("\n");
            sb.append("versao: ").append(VERSION).append("\n");
            sb.append("endereco: ").append(addrTxt).append("\n");
            sb.append("nome: ").append(name).append("\n");
            sb.append("confianca: ").append(meaningful ? "media" : "baixa").append("\n");
            sb.append("xrefs: ").append(xrefsInline(a)).append("\n");
            sb.append("strings: [");
            for (int k = 0; k < strs.size(); k++) {
                if (k > 0) sb.append(", ");
                sb.append("\"").append(strs.get(k).replace("\"", "'")).append("\"");
            }
            sb.append("]\n");
            sb.append("---\n\n");
            sb.append("# ").append(name).append(" @ ").append(addrTxt).append("\n\n");
            sb.append("## Identidade\n\n");
            sb.append("- modulo: `").append(MODULE).append("` (v").append(VERSION).append(")\n");
            sb.append("- endereco: `").append(addrTxt).append("`\n");
            sb.append("- nome Ghidra: `").append(name).append("`\n");
            sb.append("- assinatura: `").append(fn.getPrototypeString(false, false)).append("`\n");
            sb.append("- simbolo original: ").append(meaningful ? "sim (export MSVC demangled)" : "nao (FUN_/thunk gerado)").append("\n");
            sb.append("- tamanho: ").append(fn.getBody().getNumAddresses()).append(" bytes\n");
            sb.append("- thunk: ").append(fn.isThunk()).append("\n\n");
            sb.append("## Xrefs de entrada\n\n");
            sb.append(xrefsIn(a)).append("\n\n");
            sb.append("## Xrefs de saida (chamadas)\n\n");
            sb.append(xrefsOut(fn)).append("\n\n");
            sb.append("## Strings referenciadas\n\n");
            if (strs.isEmpty()) {
                sb.append("(nenhuma string literal referenciada diretamente)\n");
            } else {
                for (String s : strs) sb.append("- \"").append(s).append("\"\n");
            }
            sb.append("\n## Pseudocodigo (Ghidra decompiler)\n\n```c\n");
            sb.append(decompile(fn));
            sb.append("\n```\n\n## Interpretacao (inferencia)\n\n");
            sb.append("Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.\n");
            try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(new File(outDir, fileName)), StandardCharsets.UTF_8))) {
                pw.print(sb.toString());
            }
            println("evidence: " + fileName + " (" + name + ")");
        }
    }

    private List<String> docStrings(Function fn) {
        Set<String> out = new LinkedHashSet<>();
        InstructionIterator ii = currentProgram.getListing().getInstructions(fn.getBody(), true);
        while (ii.hasNext()) {
            Instruction ins = ii.next();
            for (Reference r : ins.getReferencesFrom()) {
                Address to = r.getToAddress();
                if (to == null) continue;
                Data d = currentProgram.getListing().getDataAt(to);
                if (d == null || !d.hasStringValue() || d.getValue() == null) continue;
                String s = d.getValue().toString();
                if (s.isEmpty() || s.length() > 200) continue;
                out.add(s);
                if (out.size() >= 8) return new ArrayList<>(out);
            }
        }
        return new ArrayList<>(out);
    }
}

