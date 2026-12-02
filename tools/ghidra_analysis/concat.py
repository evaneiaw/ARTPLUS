import re, glob, os
decompDir = r'H:\Desktop\ArtPlus\rag\evidence\F-011\ghidra\raw\decompiled'
files = sorted(glob.glob(os.path.join(decompDir, '*.md')))
sections = []
for f in files:
    c = open(f, encoding='utf-8').read()
    m = re.search(r'nome:\s*(.+)', c)
    name = m.group(1).strip() if m else '?'
    m = re.search(r'funcao:\s*(.+)', c)
    func = m.group(1).strip() if m else '?'
    m = re.search(r'assinatura:\s*(.+)', c)
    sig = m.group(1).strip() if m else ''
    mm = re.search(r'## Pseudocodigo \(Ghidra Decompiler\)\r?\n```c\r?\n(.+?)\r?\n```', c, re.S)
    code = mm.group(1) if mm else ''
    sections.append("### %s @ %s\n\nSignature: %s\n\n```c\n%s\n```" % (name, func, sig, code))
out = '\n\n---\n\n'.join(sections)
open(r'H:\Desktop\ArtPlus\rag\evidence\F-011\ghidra\_pseudocode_concat.txt', 'w', encoding='utf-8').write(out)
print('Concatenated %d pseudocode blocks' % len(sections))