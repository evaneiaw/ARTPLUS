import re, sys

PATH = r'H:\Desktop\ArtPlus\rag\evidence\F-023\ghidra\raw\DocumentPlacedArt\decompiled_all.c'
txt = open(PATH, encoding='utf-8', errors='replace').read()

blocks = {}
cur = None
buf = []
for line in txt.splitlines():
    m = re.match(r' \* FUNC ([0-9a-fA-F]+)\s+(.*)', line)
    if m:
        if cur:
            blocks[cur[0]] = (cur[1], '\n'.join(buf))
        cur = (m.group(1), m.group(2).strip())
        buf = []
        continue
    if cur:
        buf.append(line)
if cur:
    blocks[cur[0]] = (cur[1], '\n'.join(buf))

if len(sys.argv) == 1:
    print('total blocks', len(blocks))
    sys.exit()

mode = sys.argv[1]
if mode == 'grep':
    pat = sys.argv[2]
    for addr, (name, body) in blocks.items():
        if re.search(pat, body) or re.search(pat, name):
            print(addr, name)
elif mode == 'get':
    for a in sys.argv[2:]:
        key = a[2:] if a.lower().startswith('0x') else a
        if key in blocks:
            name, body = blocks[key]
            print('### %s %s' % (key, name))
            print(body)
            print()
        else:
            print('### MISSING', a)
