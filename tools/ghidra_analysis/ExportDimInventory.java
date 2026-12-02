// ExportDimInventory.java - inventory of DocumentDimensions.dll for F-020.
// No regex command-line args (cmd.exe mangles them): keyword list is hardcoded.
// Usage: -postScript ExportDimInventory.java <outDir>
// Writes: info.txt, sections.csv, functions.csv, externals.csv, rtti.csv,
//         strings.csv, string_xrefs.csv, exports.csv

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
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
import java.util.LinkedHashSet;
import java.util.Locale;
import java.util.Set;

public class ExportDimInventory extends GhidraScript {

    private static final String[] KW = {
        "dimension", "dimen", "extension", "arrow", "offset", "precis", "unit",
        "tolerance", "measur", "witness", "overshoot", "text height", "textheight",
        "leading", "trailing", "gap", "scale", "mm", "inch", "point", "degree",
        "rotation", "origin", "target", "mark", "distance", "label", "value",
        "font", "size", "decimal", "round"
    };

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String outDirPath = args.length > 0 ? args[0]
            : "H:/Desktop/ArtPlus/rag/evidence/F-020/ghidra/_raw/" + currentProgram.getName();
        File outDir = new File(outDirPath);
        outDir.mkdirs();
        println("ExportDimInventory -> " + outDir.getAbsolutePath());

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

        int n = 0;
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "functions.csv")))) {
            pw.println("Address,Name,Signature,IsThunk,ParamCount");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                String sig;
                try { sig = f.getPrototypeString(true, true); }
                catch (Throwable t) { sig = f.getSignature().getPrototypeString(true); }
                pw.println(String.format("%s,%s,\"%s\",%b,%d",
                    f.getEntryPoint(), clean(f.getName()), clean(sig),
                    f.isThunk(), f.getParameterCount()));
                n++;
            }
        }
        println("functions=" + n);

        int ext = 0;
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "externals.csv")))) {
            pw.println("Address,Name,Namespace,Type");
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext() && !monitor.isCancelled()) {
                Symbol s = si.next();
                if (!s.isExternal()) continue;
                pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(s.getName()),
                    s.getParentNamespace() != null ? clean(s.getParentNamespace().getName()) : "",
                    s.getSymbolType()));
                ext++;
            }
        }
        println("externals=" + ext);

        int exps = 0;
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "exports.csv")))) {
            pw.println("Address,Name,Namespace,Type");
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext() && !monitor.isCancelled()) {
                Symbol s = si.next();
                if (!s.isExternalEntryPoint()) continue;
                pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(s.getName()),
                    s.getParentNamespace() != null ? clean(s.getParentNamespace().getName()) : "",
                    s.getSymbolType()));
                exps++;
            }
        }
        println("exports=" + exps);

        int r = 0;
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(outDir, "rtti.csv")))) {
            pw.println("Address,Name,Type,Namespace");
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext() && !monitor.isCancelled()) {
                Symbol s = si.next();
                String nm = s.getName() == null ? "" : s.getName();
                String ns = s.getParentNamespace() != null ? s.getParentNamespace().getName() : "";
                String low = nm.toLowerCase(Locale.ROOT);
                String lns = ns.toLowerCase(Locale.ROOT);
                boolean hit = nm.contains("RTTI") || low.contains("vftable") || low.contains("vtable")
                    || s.getSymbolType() == SymbolType.CLASS
                    || lns.contains("dimension") || lns.contains("dimen")
                    || low.contains("dimension") || low.contains("dimen");
                if (!hit) continue;
                pw.println(String.format("%s,%s,%s,%s", s.getAddress(), clean(nm), s.getSymbolType(), clean(ns)));
                r++;
            }
        }
        println("rtti_like=" + r);

        ReferenceManager rm = currentProgram.getReferenceManager();
        Set<String> seen = new LinkedHashSet<>();
        int strCount = 0, xrCount = 0;
        try (PrintWriter spw = new PrintWriter(new FileWriter(new File(outDir, "strings.csv")));
             PrintWriter xpw = new PrintWriter(new FileWriter(new File(outDir, "string_xrefs.csv")))) {
            spw.println("Address,Value");
            xpw.println("StringAddr,Value,FromAddr,FromFunction,RefType");
            DataIterator dit = currentProgram.getListing().getDefinedData(true);
            while (dit.hasNext() && !monitor.isCancelled()) {
                Data d = dit.next();
                String dt = d.getDataType().getName().toLowerCase(Locale.ROOT);
                if (!(dt.contains("string") || dt.contains("unicode"))) continue;
                Object v = d.getValue();
                if (v == null) continue;
                String val = v.toString();
                if (val.isEmpty()) continue;
                spw.println(String.format("%s,\"%s\"", d.getAddress(), clean(val)));
                strCount++;
                if (!matchesKeyword(val)) continue;
                seen.add(d.getAddress().toString());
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

    private boolean matchesKeyword(String val) {
        String low = val.toLowerCase(Locale.ROOT);
        for (String k : KW) {
            if (low.contains(k)) return true;
        }
        return false;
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
