// DecompileByString.java - locate ASCII strings / addresses, resolve referencing functions,
// decompile them and write one evidence .md per function.
//
// Usage:
//   analyzeHeadless <projDir> <projName> -process <program> -noanalysis \
//     -scriptPath H:/Desktop/ArtPlus/tools/ghidra_analysis -postScript DecompileByString.java <outDir> <token> [<token> ...]
//
// token = "0x18000c1f0" (address)  |  any other text (exact ASCII string to search in memory)

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Data;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class DecompileByString extends GhidraScript {

    private DecompInterface decomp;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            println("usage: DecompileByString.java <outDir> <token> [...]");
            return;
        }
        File outDir = new File(args[0]);
        outDir.mkdirs();

        decomp = new DecompInterface();
        decomp.openProgram(currentProgram);

        Map<String, Set<Function>> tokenToFuncs = new LinkedHashMap<>();
        Map<String, List<Address>> tokenToStringAddrs = new LinkedHashMap<>();

        for (int i = 1; i < args.length; i++) {
            String tok = args[i];
            Set<Function> funcs = new LinkedHashSet<>();
            List<Address> hits = new ArrayList<>();

            if (tok.toLowerCase().startsWith("0x")) {
                Address a = toAddr(tok);
                Function f = getFunctionAt(a);
                if (f == null) f = getFunctionContaining(a);
                if (f != null) funcs.add(f);
                hits.add(a);
            } else {
                for (Address sa : findAscii(tok)) {
                    hits.add(sa);
                    Function f0 = getFunctionContaining(sa);
                    if (f0 != null) funcs.add(f0);
                    for (Reference r : getReferencesTo(sa)) {
                        Function f = getFunctionContaining(r.getFromAddress());
                        if (f != null) funcs.add(f);
                    }
                }
            }
            tokenToFuncs.put(tok, funcs);
            tokenToStringAddrs.put(tok, hits);
            println(String.format("TOKEN [%s] -> %d string addr(s), %d function(s)", tok, hits.size(), funcs.size()));
        }

        File summary = new File(outDir, "_summary.txt");
        try (PrintWriter sw = new PrintWriter(new FileWriter(summary))) {
            sw.println("program: " + currentProgram.getName());
            sw.println("executable path: " + currentProgram.getExecutablePath());
            sw.println("image base: " + currentProgram.getImageBase());
            sw.println();
            for (Map.Entry<String, List<Address>> e : tokenToStringAddrs.entrySet()) {
                sw.println("TOKEN: " + e.getKey());
                for (Address a : e.getValue()) sw.println("   string @ " + a);
                for (Function f : tokenToFuncs.get(e.getKey())) {
                    sw.println("   function " + f.getEntryPoint() + "  " + f.getName() + "  " + sig(f));
                }
                sw.println();
            }
        }

        Set<Function> done = new LinkedHashSet<>();
        for (Map.Entry<String, Set<Function>> e : tokenToFuncs.entrySet()) {
            for (Function f : e.getValue()) {
                if (!done.add(f)) continue;
                writeFunction(outDir, f, e.getKey());
            }
        }
        println("DONE: " + done.size() + " function(s) written to " + outDir.getAbsolutePath());
        decomp.dispose();
    }

    private void writeFunction(File outDir, Function f, String token) throws Exception {
        String name = f.getName();
        String prog = currentProgram.getName();
        String modulo = prog.endsWith(".dll") || prog.toLowerCase().endsWith(".exe")
                ? prog.substring(0, prog.lastIndexOf('.')) : prog;
        String addr = "0x" + f.getEntryPoint().toString();
        File out = new File(outDir, modulo + "__" + addr + ".md");

        StringBuilder sb = new StringBuilder();
        sb.append("---\n");
        sb.append("modulo: ").append(modulo).append("\n");
        sb.append("versao: 24.03.10017\n");
        sb.append("funcao: ").append(addr).append("\n");
        sb.append("nome: ").append(name).append("\n");
        sb.append("assinatura: \"").append(sig(f).replace("\"", "'")).append("\"\n");
        sb.append("confianca: media\n");
        sb.append("programa: ").append(prog).append("\n");
        sb.append("executavel: ").append(currentProgram.getExecutablePath()).append("\n");
        sb.append("token_busca: \"").append(token.replace("\"", "'")).append("\"\n");
        sb.append("---\n\n");

        sb.append("# ").append(modulo).append(" :: ").append(name)
          .append(" @ ").append(addr).append("\n\n");

        sb.append("## Xrefs de entrada\n\n");
        int inCount = 0;
        for (Reference r : getReferencesTo(f.getEntryPoint())) {
            Function caller = getFunctionContaining(r.getFromAddress());
            sb.append("- ").append(r.getFromAddress()).append("  ")
              .append(r.getReferenceType()).append("  from ")
              .append(caller != null ? caller.getName() + " @ " + caller.getEntryPoint() : "<data>")
              .append("\n");
            inCount++;
        }
        if (inCount == 0) sb.append("- (nenhuma)\n");

        sb.append("\n## Callees\n\n");
        Set<Function> callees = f.getCalledFunctions(monitor);
        List<String> calleeLines = new ArrayList<>();
        for (Function c : callees) calleeLines.add("- " + c.getEntryPoint() + "  " + c.getName());
        java.util.Collections.sort(calleeLines);
        if (calleeLines.isEmpty()) sb.append("- (nenhuma)\n");
        for (String l : calleeLines) sb.append(l).append("\n");

        sb.append("\n## Strings referenciadas no corpo\n\n");
        Set<String> strs = new LinkedHashSet<>();
        AddressSetView body = f.getBody();
        InstructionIterator it = currentProgram.getListing().getInstructions(body, true);
        while (it.hasNext()) {
            Instruction ins = it.next();
            for (Reference r : ins.getReferencesFrom()) {
                Address to = r.getToAddress();
                Data d = getDataAt(to);
                if (d != null && d.getValue() != null) {
                    String dt = d.getDataType().getName().toLowerCase();
                    if (dt.contains("string") || dt.contains("unicode")) {
                        strs.add(d.getValue().toString());
                    }
                }
            }
        }
        if (strs.isEmpty()) sb.append("- (nenhuma)\n");
        for (String s : strs) sb.append("- `").append(s.replace("`", "'")).append("`\n");

        sb.append("\n## Pseudocódigo (Ghidra 12.2, análise padrão)\n\n```c\n");
        DecompileResults res = decomp.decompileFunction(f, 120, monitor);
        if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
            sb.append(res.getDecompiledFunction().getC());
        } else {
            sb.append("/* decompilacao falhou: ")
              .append(res != null ? res.getErrorMessage() : "null result").append(" */\n");
        }
        sb.append("```\n");

        try (PrintWriter pw = new PrintWriter(new FileWriter(out))) {
            pw.print(sb);
        }
        println("WROTE " + out.getAbsolutePath());
    }

    private String sig(Function f) {
        try {
            return f.getPrototypeString(false, false);
        } catch (Exception e) {
            return f.getName();
        }
    }

    private List<Address> findAscii(String text) {
        List<Address> out = new ArrayList<>();
        byte[] pat = text.getBytes(StandardCharsets.US_ASCII);
        Memory mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.isInitialized() || b.isExecute()) continue;
            Address cur = b.getStart();
            while (cur != null && cur.compareTo(b.getEnd()) < 0) {
                Address hit = mem.findBytes(cur, b.getEnd(), pat, null, true, monitor);
                if (hit == null) break;
                out.add(hit);
                if (out.size() > 200) return out;
                try {
                    cur = hit.add(1);
                } catch (Exception e) {
                    break;
                }
            }
        }
        return out;
    }
}
