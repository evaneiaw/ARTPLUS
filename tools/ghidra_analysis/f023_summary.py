import re, sys
sys.path.insert(0, r'H:\Desktop\ArtPlus\tools\ghidra_analysis')
from importlib import util
spec = util.spec_from_file_location('g', r'H:\Desktop\ArtPlus\tools\ghidra_analysis\f023_getfunc.py')

PATH = r'H:\Desktop\ArtPlus\rag\evidence\F-023\ghidra\raw\DocumentPlacedArt\decompiled_all.c'
txt = open(PATH, encoding='utf-8', errors='replace').read()
blocks = {}
cur = None; buf = []
for line in txt.splitlines():
    m = re.match(r' \* FUNC ([0-9a-fA-F]+)\s+(.*)', line)
    if m:
        if cur: blocks[cur[0]] = (cur[1], '\n'.join(buf))
        cur = (m.group(1), m.group(2).strip()); buf = []
        continue
    if cur: buf.append(line)
if cur: blocks[cur[0]] = (cur[1], '\n'.join(buf))

targets = sys.argv[1:]
for a in targets:
    k = a[2:] if a.lower().startswith('0x') else a
    if k not in blocks:
        print('### MISSING', a); continue
    name, body = blocks[k]
    print('### %s %s' % (k, name))
    calls = []
    for c in re.findall(r'\b(FUN_[0-9a-f]+)\s*\(', body):
        if c not in calls: calls.append(c)
    strs = re.findall(r'\b(s_[A-Za-z0-9_.\-]+)', body)
    seen = []
    for s in strs:
        if s not in seen: seen.append(s)
    print('  calls(%d): %s' % (len(calls), ', '.join(calls[:40])))
    print('  strings: %s' % ', '.join(seen[:14]))
    print('  lines:', len(body.splitlines()))
    print()
