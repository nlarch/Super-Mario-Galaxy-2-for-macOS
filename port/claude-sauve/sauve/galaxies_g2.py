"""Table des galaxies du bloc GALA, lue dans l'image du disque : noms triés, nombre de scénarios."""
import struct
DELTA = 0x78000
FST = '/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/root-observation/native-resource-preparation/reference-original-fst.bin'
def yaz0(b):
    n = struct.unpack('>I', b[4:8])[0]; o = bytearray(); i = 16
    while len(o) < n:
        c = b[i]; i += 1
        for k in range(8):
            if len(o) >= n: break
            if c & (0x80 >> k): o.append(b[i]); i += 1
            else:
                a = b[i]; d = ((a & 15) << 8 | b[i + 1]) + 1; m = a >> 4; i += 2
                if m == 0: m = b[i] + 0x12; i += 1
                else: m += 2
                for _ in range(m): o.append(o[-d])
    return bytes(o)
def fichiers(base):
    f = open(base + FST, 'rb').read(); n = struct.unpack('>I', f[8:12])[0]; st = n * 12; out = {}; path = []; ends = []
    for i in range(1, n):
        w = struct.unpack('>III', f[i * 12:i * 12 + 12]); o = st + (w[0] & 0xffffff); nm = f[o:f.index(b'\0', o)].decode('latin1')
        while ends and i >= ends[-1]: ends.pop(); path.pop()
        if w[0] >> 24: path.append(nm); ends.append(w[2])
        else: out['/'.join(path + [nm])] = (w[1] << 2, w[2])
    return out
def rarc(b):
    if b[:4] == b'Yaz0': b = yaz0(b)
    data = struct.unpack('>I', b[0xC:0x10])[0] + 0x20; nf, fo, sl, so = struct.unpack('>IIII', b[0x28:0x38]); fo += 0x20; so += 0x20; r = {}
    for k in range(nf):
        _, _, fn, off, size = struct.unpack('>HHIII', b[fo + k * 20:fo + k * 20 + 16]); o = so + (fn & 0xffffff)
        r[b[o:b.index(b'\0', o)].decode('latin1')] = b[data + off:data + off + size]
    return r
def table(base):
    iso = open(base + '/discs/Galaxy2-USA.nkit.iso', 'rb'); f = fichiers(base)
    def lire(k):
        o, s = f[k]; iso.seek(o + DELTA); return iso.read(s)
    t = rarc(lire('ObjectData/SystemDataTable.arc'))['GalaxyDataTable.bcsv']
    rows, cols, dof, rsz = struct.unpack('>IIII', t[:16]); col = None
    h = 0
    for c in b'GalaxyName': h = (c + h * 31) & 0xffffffff
    for k in range(cols):
        ha, _, o, _, _ = struct.unpack('>IIHBB', t[16 + k * 12:28 + k * 12])
        if ha == h: col = o
    sp = dof + rows * rsz; noms = []
    for r in range(rows):
        v = struct.unpack('>I', t[dof + r * rsz + col:dof + r * rsz + col + 4])[0]; noms.append(t[sp + v:t.index(b'\0', sp + v)].decode())
    out = []
    for n in sorted(noms):
        d = rarc(lire('StageData/%s/%sScenario.arc' % (n, n)))
        k = next(x for x in d if x.lower() == 'scenariodata.bcsv')
        out.append((n, struct.unpack('>I', d[k][:4])[0]))
    return out
