"""Rebuild ids.txt + index rows for F-016 evidence from the generated .md files."""
import os
import re
import glob

base = r"H:\Desktop\ArtPlus\rag\evidence\F-016\ghidra"
rows = []
for path in glob.glob(os.path.join(base, "DocumentVariableData__0x*.md")):
    text = open(path, encoding="utf-8").read()
    m = re.match(r"---\n(.*?)\n---\n", text, re.S)
    if not m:
        print("NO-FRONTMATTER", path)
        continue
    fm = {}
    for line in m.group(1).splitlines():
        if ":" in line:
            k, v = line.split(":", 1)
            fm[k.strip()] = v.strip()
    addr = fm.get("endereco", "")
    if not re.fullmatch(r"0x[0-9A-F]+", addr):
        print("BAD-ADDR", path, addr)
        continue
    rows.append((addr, fm.get("nome", "?"), fm.get("confianca", "?"), os.path.basename(path)))

rows.sort(key=lambda r: int(r[0], 16))
ids = ["GHIDRA-DocumentVariableData-%s" % r[0] for r in rows]
open(os.path.join(base, "ids.txt"), "w", encoding="utf-8", newline="\n").write("\n".join(ids) + "\n")

with open(os.path.join(base, "index_rows.tsv"), "w", encoding="utf-8", newline="\n") as f:
    for addr, name, conf, fn in rows:
        f.write("%s\t%s\t%s\t%s\n" % (addr, name, conf, fn))
print("files:", len(rows))
print("version check:", {open(os.path.join(base, r[3]), encoding="utf-8").read().count("versao: 24.03.10017") for r in rows})
