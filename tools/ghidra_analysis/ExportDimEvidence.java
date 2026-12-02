// ExportDimEvidence.java - write one F-020 Ghidra evidence .md per function.
// Frontmatter required by scripts/gate.py: modulo, versao, endereco, funcao, confianca.
//
// Usage: -postScript ExportDimEvidence.java <outDir> <addrListFile>
// addrListFile: "#" comment lines, or: 0xADDR [<tab> label [<tab> confianca]]
// confianca defaults to "media".

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.Reference;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;

public class ExportDimEvidence extends GhidraScript {

    private DecompInterface decomp;
    private String modulo;
    private String fileBase;
    private String sha;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            println("usage: ExportDimEvidence.java <outDir> <addrListFile>");
            return;
        }
        File outDir = new File(args[0]);
        outDir.mkdirs();

        String prog = currentProgram.getName();
        fileBase = prog.endsWith(".dll") || prog.toLowerCase(Locale.ROOT).endsWith(".exe")
            ? prog.substring(0, prog.lastIndexOf('.')) : prog;
        modulo = prog.endsWith(".dll") ? prog : fileBase + ".dll";
        sha = String.valueOf(currentProgram.getExecutableSHA256());

        decomp = new DecompInterface();
        decomp.openProgram(currentProgram);

        int written = 0;
        try (BufferedReader br = new BufferedReader(new FileReader(args[1]))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] parts = line.split("\t");
                String addrText = parts[0].trim();
                String hex = addrText.toLowerCase(Locale.ROOT).replace("0x", "");
                Address a;
                try {
                    a = currentProgram.getAddressFactory().getDefaultAddressSpace()
                        .getAddress(Long.parseUnsignedLong(hex, 16));
                } catch (Exception e) {
                    println("SKIP (bad address) " + addrText + " : " + e);
                    continue;
                }
                Function f = getFunctionAt(a);
                if (f == null) f = getFunctionContaining(a);
                if (f == null) {
                    println("SKIP (no function) " + addrText);
                    continue;
                }
                String label = parts.length > 1 && !parts[1].trim().isEmpty()
                    ? parts[1].trim() : f.getName();
                String conf = parts.length > 2 && !parts[2].trim().isEmpty()
                    ? parts[2].trim() : "media";
                writeFunction(outDir, f, label, conf);
                written++;
            }
        }
        println("DONE " + written + " file(s) -> " + outDir.getAbsolutePath());
        decomp.dispose();
    }

    private void writeFunction(File outDir, Function f, String label, String conf) throws Exception {
        String addr = "0x" + f.getEntryPoint().toString().toLowerCase(Locale.ROOT);
        String addrFile = "0x" + f.getEntryPoint().toString();
        File out = new File(outDir, fileBase + "__" + addr + ".md");

        // xrefs in
        List<String> inRefs = new ArrayList<>();
        for (Reference r : getReferencesTo(f.getEntryPoint())) {
            Function caller = getFunctionContaining(r.getFromAddress());
            inRefs.add(r.getFromAddress().toString()
                + " " + r.getReferenceType()
                + " from " + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "<data>"));
        }

        // strings in body
        Set<String> strs = new LinkedHashSet<>();
        AddressSetView body = f.getBody();
        InstructionIterator it = currentProgram.getListing().getInstructions(body, true);
        while (it.hasNext()) {
            Instruction ins = it.next();
            for (Reference r : ins.getReferencesFrom()) {
                Data d = getDataAt(r.getToAddress());
                if (d == null || d.getValue() == null) continue;
                String dt = d.getDataType().getName().toLowerCase(Locale.ROOT);
                if (dt.contains("string") || dt.contains("unicode")) {
                    String s = d.getValue().toString();
                    if (!s.isEmpty()) strs.add(s);
                }
            }
        }

        StringBuilder sb = new StringBuilder();
        sb.append("---\n");
        sb.append("modulo: ").append(modulo).append("\n");
        sb.append("versao: 24.03.10017\n");
        sb.append("endereco: ").append(addrFile).append("\n");
        sb.append("funcao: ").append(label.replace("\n", " ")).append("\n");
        sb.append("nome: ").append(f.getName()).append("\n");
        sb.append("assinatura: \"").append(sig(f).replace("\"", "'")).append("\"\n");
        sb.append("confianca: ").append(conf).append("\n");
        sb.append("binario_sha256: ").append(sha).append("\n");
        sb.append("xrefs: [");
        StringBuilder xr = new StringBuilder();
        for (String s : inRefs) {
            if (xr.length() > 0) xr.append(", ");
            xr.append(s.split(" ")[0]);
        }
        sb.append(xr).append("]\n");
        sb.append("strings: [");
        StringBuilder st = new StringBuilder();
        for (String s : strs) {
            if (st.length() > 0) st.append(", ");
            st.append("\"").append(s.replace("\"", "'").replace("\n", " ")).append("\"");
        }
        sb.append(st).append("]\n");
        sb.append("---\n\n");

        sb.append("# ").append(modulo).append(" :: ").append(f.getName())
          .append(" @ ").append(addrFile).append("\n\n");
        sb.append("**Rotulo de trabalho:** `").append(label).append("`  \n");
        sb.append("**Assinatura (Ghidra):** `").append(sig(f)).append("`  \n");
        sb.append("**Confianca:** ").append(conf).append("\n\n");

        sb.append("## Xrefs de entrada\n\n");
        if (inRefs.isEmpty()) sb.append("- (nenhuma)\n");
        for (String s : inRefs) sb.append("- ").append(s).append("\n");

        sb.append("\n## Callees\n\n");
        Set<Function> callees = f.getCalledFunctions(monitor);
        List<String> calleeLines = new ArrayList<>();
        for (Function c : callees) calleeLines.add("- " + c.getEntryPoint() + "  " + c.getName());
        java.util.Collections.sort(calleeLines);
        if (calleeLines.isEmpty()) sb.append("- (nenhuma)\n");
        for (String l : calleeLines) sb.append(l).append("\n");

        sb.append("\n## Strings referenciadas no corpo\n\n");
        if (strs.isEmpty()) sb.append("- (nenhuma)\n");
        for (String s : strs) sb.append("- `").append(s.replace("`", "'")).append("`\n");

        sb.append("\n## Pseudocodigo (Ghidra 12.2, analise padrao)\n\n```c\n");
        DecompileResults res = decomp.decompileFunction(f, 180, monitor);
        if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
            sb.append(res.getDecompiledFunction().getC());
        } else {
            sb.append("/* decompilacao falhou: ")
              .append(res != null ? res.getErrorMessage() : "null result").append(" */\n");
        }
        sb.append("```\n");

        try (PrintWriter pw = new PrintWriter(new FileWriter(out))) {
            pw.print(sb.toString());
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
}
