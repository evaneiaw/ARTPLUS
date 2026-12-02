"""Minimal PE header/export/import dumper for F-016 evidence (stdlib only)."""
import struct, sys, hashlib, os

path = sys.argv[1]
data = open(path, "rb").read()
print("file:", path)
print("size:", len(data))
print("sha256:", hashlib.sha256(data).hexdigest().upper())

pe = struct.unpack_from("<I", data, 0x3C)[0]
assert data[pe:pe + 4] == b"PE\0\0"
machine, nsec, tds, ptrsym, nsym, optsz, chars = struct.unpack_from("<HHIIIHH", data, pe + 4)
print("machine: 0x%04X" % machine, "sections:", nsec, "timestamp: %d" % tds)
opt = pe + 24
magic = struct.unpack_from("<H", data, opt)[0]
print("optional magic: 0x%04X (%s)" % (magic, "PE32+" if magic == 0x20B else "PE32"))
imgbase = struct.unpack_from("<Q", data, opt + 24)[0] if magic == 0x20B else struct.unpack_from("<I", data, opt + 28)[0]
print("image base: 0x%X" % imgbase)
# data directories
ddoff = opt + (112 if magic == 0x20B else 96)
nrva = struct.unpack_from("<I", data, ddoff - 4)[0]
dirs = [struct.unpack_from("<II", data, ddoff + 8 * i) for i in range(nrva)]
sects = []
soff = opt + optsz
for i in range(nsec):
    b = data[soff + 40 * i: soff + 40 * (i + 1)]
    name = b[:8].rstrip(b"\0").decode("latin1")
    vsz, va, rsz, rp = struct.unpack_from("<IIII", b, 8)
    ch = struct.unpack_from("<I", b, 36)[0]
    sects.append((name, va, vsz, rp, rsz, ch))
print("\nsections (name, VA, VSize, RawPtr, RawSize, chars):")
for s in sects:
    print("  %-8s 0x%08X 0x%07X 0x%08X 0x%07X 0x%08X" % s)

def rva2off(rva):
    for name, va, vsz, rp, rsz, ch in sects:
        if va <= rva < va + max(vsz, rsz):
            return rp + (rva - va)
    return None

def cstr(off):
    end = data.index(b"\0", off)
    return data[off:end].decode("latin1")

# exports
erva, esz = dirs[0]
if erva:
    eo = rva2off(erva)
    _, _, _, _, name_rva, base, nfunc, nnames, afunc, anames, aord = struct.unpack_from("<IIHHIIIIIII", data, eo)
    print("\nexport dir RVA: 0x%X size: %d" % (erva, esz))
    print("dll name:", cstr(rva2off(name_rva)))
    print("ordinal base:", base)
    print("number of functions:", nfunc)
    print("number of names:", nnames)
    names = []
    for i in range(nnames):
        nr = struct.unpack_from("<I", data, rva2off(anames) + 4 * i)[0]
        names.append(cstr(rva2off(nr)))
    print("export names (addr  name):")
    for i in range(nnames):
        nr = struct.unpack_from("<I", data, rva2off(anames) + 4 * i)[0]
        nm = cstr(rva2off(nr))
        ordv = struct.unpack_from("<H", data, rva2off(aord) + 2 * i)[0]
        frva = struct.unpack_from("<I", data, rva2off(afunc) + 4 * ordv)[0]
        print("  0x%X  %s" % (imgbase + frva, nm))
else:
    print("\nno export directory (RVA 0)")

# imports
irva, isz = dirs[1]
if irva:
    io = rva2off(irva)
    print("\nimports:")
    i = 0
    while True:
        oft, ts, fc, nrva_, ft = struct.unpack_from("<IIIII", data, io + 20 * i)
        if nrva_ == 0 and ft == 0:
            break
        dll = cstr(rva2off(nrva_))
        fnames = []
        thunk = oft or ft
        to = rva2off(thunk)
        j = 0
        while True:
            v = struct.unpack_from("<Q", data, to + 8 * j)[0]
            if v == 0:
                break
            if not (v & (1 << 63)):
                fnames.append(cstr(rva2off(v & 0x7FFFFFFF) + 2))
            else:
                fnames.append("#%d" % (v & 0xFFFF))
            j += 1
        print("  %s: %d funcs" % (dll, len(fnames)))
        for fn in fnames:
            print("     ", fn)
        i += 1
else:
    print("\nno import directory (RVA 0)")
