// ExportBinInventory.java - inventory of a PE program: identity, sections, symbols,
// externals, RTTI/class-ish symbols, strings and string xrefs.
// Usage: -postScript ExportBinInventory.java <outDir> [keywordRegex]
// Writes: info.txt, sections.csv, functions.csv, externals.csv, rtti.csv, strings.csv, string_xrefs.csv

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolType;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.regex.Pattern;

public class ExportBinInventory extends GhidraScript {

    private static final String DEFAULT_KW =
        "(?i)(barcode|bar code|code128|code 128|code39|code 39|codabar|ean|upc|itf|interleaved|"
        + "datamatrix|qr|pdf417|symbolog|narrowbar|narrow bar|barwidth|bar width|checksum|"
        + "multicolor|separation|humanreadable|human readable|quietzone|quiet zone|ratio)";

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String outDirPath = args.length > 0 ? args[0]
            : "H:/Desktop/ArtPlus/rag/evidence/F-019/ghidra/_raw/" + currentProgram.getName();
        String kw = args.length > 1 ? args[1] : DEFAULT_KW;
        Pattern kwPat = Pattern.compile(kw);

        File outDir = new File(outDirPath);
        outDir.mkdirs();
        println("ExportBinInventory -> " + outDir.getAbsolutePath());

        exportInfo(outDir);

        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "sections.csv")))) {
            pw.println("Name,Start,End,Size,Read,Write,Execute,Type,Initialized");
            for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
                pw.println(String.format("%s,%s,%s,%d,%b,%b,%b,%s,%b",
                    clean(b.getName()), b.getStart(), b.getEnd(), b.getSize(),
                    b.isRead(), b.isWrite(), b.isExecute(),
                    b.getType() != null ? b.getType().toString() : "", b.isInitialized()));
            }
        }

        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "functions.csv")))) {
            pw.println("Address,Name,Signature,IsThunk,ParamCount");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            int n = 0;
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                String sig = "";
                try { sig = f.getPrototypeString(true, true); } catch (Throwable t) { sig = f.getSignature().getPrototypeString(true); }
                pw.println(String.format("%s,%s,\"%s\",%b,%d",
                    f.getEntryPoint(), clean(f.getName()), clean(sig),
                    f.isThunk(), f.getParameterCount()));
                n++;
            }
            println("functions=" + n);
        }

        int ext = 0;
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "externals.csv")))) {
            pw.println("Address,Name,Namespace,Type");
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext() && !monitor.isCancelled()) {
                Symbol s = si.next();
                if (s.isExternal()) {
                    pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(s.getName()),
                        s.getParentNamespace() != null ? clean(s.getParentNamespace().getName()) : "",
                        s.getSymbolType()));
                    ext++;
                }
            }
            println("externals=" + ext);
        }

        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "rtti.csv")))) {
            pw.println("Address,Name,Type,Namespace");
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            int r = 0;
            while (si.hasNext() && !monitor.isCancelled()) {
                Symbol s = si.next();
                String nm = s.getName() == null ? "" : s.getName();
                String ns = s.getParentNamespace() != null ? s.getParentNamespace().getName() : "";
                boolean hit = nm.contains("RTTI") || nm.toLowerCase().contains("vftable")
                    || nm.toLowerCase().contains("vtable") || s.getSymbolType() == SymbolType.CLASS
                    || (ns != null && (ns.toLowerCase().contains("barcode") || ns.toLowerCase().contains("code")));
                if (hit) {
                    pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(nm), s.getSymbolType(), clean(ns)));
                    r++;
                }
            }
            println("rtti_like=" + r);
        }

        ReferenceManager rm = currentProgram.getReferenceManager();
        int strCount = 0, xrCount = 0;
        try (PrintWriter spw = new PrintWriter(new FileWriter(new File(outDir, "strings.csv")));
             PrintWriter xpw = new PrintWriter(new FileWriter(new File(outDir, "string_xrefs.csv")))) {
            spw.println("Address,Value");
            xpw.println("StringAddr,Value,FromAddr,FromFunction,RefType");
            DataIterator dit = currentProgram.getListing().getDefinedData(true);
            while (dit.hasNext() && !monitor.isCancelled()) {
                Data d = dit.next();
                String dt = d.getDataType().getName().toLowerCase();
                if (!(dt.contains("string") || dt.contains("unicode"))) continue;
                Object v = d.getValue();
                if (v == null) continue;
                String val = v.toString();
                if (val.isEmpty()) continue;
                spw.println(String.format("%s,\"%s\"", d.getAddress(), clean(val)));
                strCount++;
                if (!kwPat.matcher(val).find()) continue;
                for (Reference ref : rm.getReferencesTo(d.getAddress())) {
                    Address from = ref.getFromAddress();
                    Function cf = currentProgram.getFunctionManager().getFunctionContaining(from);
                    xpw.println(String.format("%s,\"%s\",%s,%s,%s", d.getAddress(), clean(val),
                        from, cf != null ? clean(cf.getName()) : "-", ref.getReferenceType()));
                    xrCount++;
                }
            }
        }
        println("strings=" + strCount + " keyword_string_xrefs=" + xrCount);
        println("DONE " + currentProgram.getName());
    }

    private void exportInfo(File outDir) throws Exception {
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "info.txt")))) {
            pw.println("name=" + currentProgram.getName());
            pw.println("executablePath=" + currentProgram.getExecutablePath());
            pw.println("executableFormat=" + currentProgram.getExecutableFormat());
            pw.println("md5=" + currentProgram.getExecutableMD5());
            pw.println("sha256=" + currentProgram.getExecutableSHA256());
            pw.println("language=" + currentProgram.getLanguageID());
            pw.println("compilerSpec=" + currentProgram.getCompilerSpec().getCompilerSpecID());
            pw.println("imageBase=" + currentProgram.getImageBase());
            pw.println("minAddress=" + currentProgram.getMinAddress() + " maxAddress=" + currentProgram.getMaxAddress());
            pw.println("functionCount=" + currentProgram.getFunctionManager().getFunctionCount());
            pw.println("symbolCount=" + currentProgram.getSymbolTable().getNumSymbols());
            pw.println("dataTypeCount=" + currentProgram.getDataTypeManager().getDataTypeCount(false));
            pw.println("metadata=" + currentProgram.getMetadata());
        }
        println("info written");
    }

    private String clean(String s) {
        if (s == null) return "";
        return s.replace("\"", "\"\"").replace("\n", " ").replace("\r", " ").replace(",", ";");
    }
}
