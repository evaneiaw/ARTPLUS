import struct
p = r"C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentVariableData.dll"
d = open(p, "rb").read()
pe = struct.unpack_from("<I", d, 0x3C)[0]
optsz = struct.unpack_from("<H", d, pe + 20)[0]
opt = pe + 24
dd = opt + 112
erva, esz = struct.unpack_from("<II", d, dd)
print("erva", hex(erva), "esz", esz, "optsz", optsz)
so = opt + optsz
for i in range(6):
    b = d[so + 40 * i: so + 40 * (i + 1)]
    print(b[:8], struct.unpack_from("<IIII", b, 8))


def r2o(rva):
    for i in range(6):
        b = d[so + 40 * i: so + 40 * (i + 1)]
        vsz, va, rsz, rp = struct.unpack_from("<IIII", b, 8)
        if va <= rva < va + max(vsz, rsz):
            return rp + (rva - va)
    return None


eo = r2o(erva)
f = struct.unpack_from("<IIHHIIIIII", d, eo)
print("fields", [hex(x) for x in f])
nr = f[3]
print("name rva", hex(nr), "pos", hex(r2o(nr)))
print(d[r2o(nr): r2o(nr) + 40])
