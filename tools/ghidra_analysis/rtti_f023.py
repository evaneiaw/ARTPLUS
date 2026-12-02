import struct, re

p = r'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll'
d = open(p, 'rb').read()
base = 0x180000000

# section map
e = struct.unpack_from('<I', d, 0x3C)[0]
coff = e + 4
nsec, = struct.unpack_from('<H', d, coff + 2)
optsize, = struct.unpack_from('<H', d, coff + 16)
secs = []
so = coff + 20 + optsize
for i in range(nsec):
    o = so + i * 40
    nm = d[o:o+8].rstrip(b'\0').decode('latin1')
    vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
    secs.append((nm, va, vs, rp, rs))

def rva(off):
    for nm, va, vs, rp, rs in secs:
        if rp <= off < rp + rs:
            return va + (off - rp)
    return None

# MSVC RTTI type descriptors: ".?AV<name>@@" etc, null-terminated ascii
print("=== RTTI TypeDescriptor names mentioning PlacedArt / DocumentPlacedArt ===")
seen = set()
for m in re.finditer(rb'\.\?A[VU][\x20-\x7e]{3,400}?\x00', d):
    s = m.group(0)[:-1].decode('latin1')
    if 'PlacedArt' in s or 'PlaceParameters' in s:
        r = rva(m.start())
        if s not in seen:
            seen.add(s)
            print('%s  %s' % (hex(base + r) if r else '?', s))
print("total unique:", len(seen))
