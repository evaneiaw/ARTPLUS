import struct, sys, hashlib

p = r'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll'
d = open(p, 'rb').read()
print('size', len(d))
print('sha256', hashlib.sha256(d).hexdigest().upper())

e_lfanew = struct.unpack_from('<I', d, 0x3C)[0]
print('e_lfanew', hex(e_lfanew), 'sig', d[e_lfanew:e_lfanew+4])
coff = e_lfanew + 4
machine, nsec, tstamp, psym, nsym, optsize, chars = struct.unpack_from('<HHIIIHH', d, coff)
print('machine', hex(machine), 'sections', nsec, 'optsize', optsize, 'chars', hex(chars))
opt = coff + 20
magic = struct.unpack_from('<H', d, opt)[0]
print('opt magic', hex(magic))
pe32p = magic == 0x20b
if pe32p:
    image_base = struct.unpack_from('<Q', d, opt + 24)[0]
    sec_align, file_align = struct.unpack_from('<II', d, opt + 32)
    sizeof_image = struct.unpack_from('<I', d, opt + 56)[0]
    ddir_off = opt + 112
else:
    image_base = struct.unpack_from('<I', d, opt + 28)[0]
    sec_align, file_align = struct.unpack_from('<II', d, opt + 32)
    sizeof_image = struct.unpack_from('<I', d, opt + 56)[0]
    ddir_off = opt + 96
print('image_base', hex(image_base))
print('section_align', hex(sec_align), 'file_align', hex(file_align))
print('size_of_image', hex(sizeof_image))

names = ['export','import','resource','exception','security','reloc','debug','arch','globalptr','tls','loadcfg','bound','iat','delay','clr']
print('--- data directories ---')
for i in range(16):
    rva, sz = struct.unpack_from('<II', d, ddir_off + i*8)
    if rva or sz:
        print('%-10s rva=0x%08X size=0x%X' % (names[i], rva, sz))

sec_off = opt + optsize
print('--- sections ---')
secs = []
for i in range(nsec):
    o = sec_off + i*40
    nm = d[o:o+8].rstrip(b'\0').decode('latin1')
    vsize, vaddr, rawsize, rawptr = struct.unpack_from('<IIII', d, o+8)
    sc = struct.unpack_from('<I', d, o+36)[0]
    secs.append((nm, vaddr, vsize, rawptr, rawsize, sc))
    print('%-10s VA=0x%08X VSize=0x%-8X RawPtr=0x%08X RawSize=0x%-8X Chars=0x%08X' % (nm, vaddr, vsize, rawptr, rawsize, sc))

def off2rva(off):
    for nm, va, vs, rp, rs, sc in secs:
        if rp <= off < rp + rs:
            return va + (off - rp)
    return None

def rva2off(rva):
    for nm, va, vs, rp, rs, sc in secs:
        if va <= rva < va + max(vs, rs):
            return rp + (rva - va)
    return None

# exports
exp_rva = struct.unpack_from('<I', d, ddir_off + 0)[0]
exp_sz = struct.unpack_from('<I', d, ddir_off + 4)[0]
print('--- exports --- rva=0x%X size=0x%X' % (exp_rva, exp_sz))
if exp_rva:
    eo = rva2off(exp_rva)
    (chars_e, ts, maj, mnr, name_rva, base_o, nfunc, nname, afunc, aname, aord) = struct.unpack_from('<IIHHIIIIIII', d, eo)
    nm_rva = name_rva
    nm_off = rva2off(nm_rva)
    end = d.index(b'\0', nm_off)
    print('dll_name', d[nm_off:end].decode('latin1'))
    print('ordinal_base', base_o, 'num_functions', nfunc, 'num_names', nname)
    for i in range(nname):
        nr = struct.unpack_from('<I', d, rva2off(aname) + i*4)[0]
        no = rva2off(nr)
        e2 = d.index(b'\0', no)
        nn = d[no:e2].decode('latin1')
        ordv = struct.unpack_from('<H', d, rva2off(aord) + i*2)[0]
        fr = struct.unpack_from('<I', d, rva2off(afunc) + ordv*4)[0]
        print('  EXPORT %-60s rva=0x%X va=0x%X' % (nn, fr, image_base + fr))
