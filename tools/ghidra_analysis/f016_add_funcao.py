import glob, os, re

base = r"H:\Desktop\ArtPlus\rag\evidence\F-016\ghidra"
files = sorted(glob.glob(os.path.join(base, "DocumentVariableData__0x*.md")))
changed = 0
skipped = []
for p in files:
    t = open(p, encoding="utf-8", newline="").read()
    m = re.match(r"---\r?\n(.*?)\r?\n---\r?\n", t, re.S)
    if not m:
        skipped.append((os.path.basename(p), "no-frontmatter"))
        continue
    fm = m.group(1)
    if re.search(r"^funcao:\s*\S+", fm, re.M):
        skipped.append((os.path.basename(p), "already-has-funcao"))
        continue
    nm = re.search(r"^nome:\s*(.+)$", fm, re.M)
    if not nm:
        skipped.append((os.path.basename(p), "no-nome"))
        continue
    nome = nm.group(1).strip()
    nl = "\r\n" if "\r\n" in fm else "\n"
    new_fm = fm.replace(nm.group(0), nm.group(0) + nl + "funcao: " + nome, 1)
    new_t = t[:m.start(1)] + new_fm + t[m.end(1):]
    assert new_t != t
    open(p, "w", encoding="utf-8", newline="").write(new_t)
    changed += 1

print("files:", len(files), "changed:", changed)
print("skipped:", skipped)

# verification
bad = []
for p in files:
    t = open(p, encoding="utf-8").read()
    fm = re.match(r"---\n(.*?)\n---\n", t, re.S)
    if not fm:
        bad.append((os.path.basename(p), "fm"))
        continue
    body = fm.group(1)
    for field in ("modulo", "versao", "endereco", "nome", "funcao", "confianca"):
        if not re.search(r"^%s:\s*\S+" % field, body, re.M):
            bad.append((os.path.basename(p), field))
    if re.search(r"^funcao:\s*0x\.\.\.", body, re.M):
        bad.append((os.path.basename(p), "placeholder"))
print("bad:", bad)
