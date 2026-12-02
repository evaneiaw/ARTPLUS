import os, re, json

ROOT = r"H:\Desktop\ArtPlus"
RAW = os.path.join(ROOT, "rag", "evidence", "F-011", "ghidra", "raw", "decompiled")
EVID = os.path.join(ROOT, "rag", "evidence", "F-011", "ghidra")

# Addresses to register as new GHIDRA evidence (focus functions not yet registered).
NEW = [
    ("0x180053f00", "alta", "AESyncDirectory"),
    ("0x180065ce0", "alta", "RefreshSmartNames"),
    ("0x180012c80", "alta", "GetJobBarcodeProperties"),
    ("0x1800618a0", "alta", "AddPrintingMethod"),
    ("0x1800618d0", "alta", "GetPrintingMethods"),
    ("0x180061920", "alta", "RefreshPrintingMethods"),
    ("0x180061940", "alta", "RemovePrintingMethod"),
    ("0x180065b90", "alta", "GetDotGainCurves"),
    ("0x1800143f0", "media", "Disconnect"),
    ("0x180014400", "media", "GetAuthenticationMethods"),
    ("0x1800542b0", "media", "MapDataCenterURIToPath"),
    ("0x1800546f0", "media", "MapPathToDataCenterURI"),
    ("0x180054de0", "media", "SyncURIFromServer"),
    ("0x180065a40", "media", "IsResourceUpToDate"),
]

def find_raw(addr):
    norm = addr.lower().replace("0x","")
    for f in os.listdir(RAW):
        if f.endswith(".md") and norm in f.lower():
            return os.path.join(RAW, f)
    return None

def parse_raw(path):
    txt = open(path, encoding="utf-8").read()
    name = None
    sig = None
    callers = []
    callees = []
    strs = []
    code_start = txt.find("## Pseudocodigo")
    code = ""
    if code_start >= 0:
        code = txt[code_start:]
    m = re.search(r"^nome:\s*(.+)$", txt, re.M)
    if m: name = m.group(1).strip()
    m = re.search(r"^assinatura:\s*(.+)$", txt, re.M)
    if m: sig = m.group(1).strip()
    # callers
    in_callers = False
    in_callees = False
    in_strs = False
    for line in txt.splitlines():
        s = line.strip()
        if s.startswith("## Callers"):
            in_callers = True; in_callees = False; in_strs = False; continue
        if s.startswith("## Callees"):
            in_callers = False; in_callees = True; in_strs = False; continue
        if s.startswith("## Strings"):
            in_callers = False; in_callees = False; in_strs = True; continue
        if s.startswith("## Pseudocodigo"):
            in_callers = False; in_callees = False; in_strs = False; continue
        if s.startswith("- "):
            val = s[2:].strip()
            if in_callers:
                # extract address part before ' ->'
                m2 = re.match(r"(0x[0-9a-fA-F]+)", val)
                if m2: callers.append(m2.group(1))
            elif in_callees:
                m2 = re.match(r"(0x[0-9a-fA-F]+)", val)
                if m2: callees.append(m2.group(1))
            elif in_strs:
                m2 = re.search(r":\s*(.+)$", val)
                if m2:
                    sval = m2.group(1).strip()
                    if len(sval) >= 3:
                        strs.append(sval)
    # dedup strings preserving order
    seen = set(); dedup = []
    for s in strs:
        if s not in seen:
            seen.add(s); dedup.append(s)
    strs = dedup[:20]
    return name, sig, callers, callees, strs, code

for addr, conf, hint in NEW:
    rawpath = find_raw(addr)
    if not rawpath:
        print("RAW NOT FOUND", addr)
        continue
    name, sig, callers, callees, strs, code = parse_raw(rawpath)
    if not name:
        name = hint
    # build xrefs list: callers (unique)
    xrefs = list(dict.fromkeys(callers))[:10]
    # if no callers, use callees? keep callers
    if not xrefs:
        xrefs = []
    # strings list: filter hex-only noise? keep
    str_list = strs[:15]
    if not str_list:
        str_list = []
    outpath = os.path.join(EVID, f"DocumentAutomationEngine__{addr.replace('0x','')}.md")
    # header
    lines = []
    lines.append("---")
    lines.append("modulo: DocumentAutomationEngine.dll")
    lines.append("versao: 24.03.10017")
    lines.append(f"funcao: {addr}")
    lines.append(f"nome: {name}")
    lines.append(f"confianca: {conf}")
    lines.append(f"xrefs: {json.dumps(xrefs)}")
    lines.append(f"strings: {json.dumps(str_list)}")
    lines.append("---")
    lines.append("")
    lines.append(f"# {name} @ {addr}")
    lines.append("")
    lines.append(f"Funcao exportada/registrada (RVA {addr}) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo).")
    lines.append(f"Assinatura Ghidra: {sig if sig else '(nao disponivel)'}.")
    lines.append("Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/" + os.path.basename(rawpath) + ".")
    lines.append("Papel candidato a F-011 (integracao Automation Engine / DataCenter) - inferencia; mapeamento final depende da spec.")
    lines.append("")
    lines.append("## Evidencia")
    lines.append("")
    lines.append(f"- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/{os.path.basename(rawpath)}")
    lines.append(f"- Xrefs de entrada (callers): {len(callers)}")
    lines.append(f"- Chamadas (callees): {len(callees)}")
    lines.append(f"- Strings vizinhas: {len(strs)}")
    lines.append("")
    lines.append("## Xrefs de entrada (callers)")
    if not callers:
        lines.append("(nenhum)")
    for c in callers:
        lines.append(f"- {c}")
    lines.append("")
    lines.append("## Xrefs de saida (callees)")
    if not callees:
        lines.append("(nenhum)")
    for c in callees:
        lines.append(f"- {c}")
    lines.append("")
    lines.append("## Strings referenciadas")
    if not strs:
        lines.append("(nenhuma)")
    for s in strs:
        lines.append(f"- {s}")
    lines.append("")
    lines.append("## Pseudocodigo (Ghidra Decompiler)")
    lines.append("Ver arquivo raw/decompiled acima.")
    lines.append("")
    with open(outpath, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    print("WROTE", outpath)

print("DONE")
