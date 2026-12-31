#!/usr/bin/python3
"""Empreinte du code d'un build, fonction par fonction, et liste de ce qui a changé entre deux builds.

Usage :
  empreinte.py diff ANCIEN NOUVEAU    -> une ligne par fonction changée : « objet.o<TAB>symbole<TAB>ajout|retrait|change »
Le code vient de build/BUILD/Petari.app (arm64) et les limites des fonctions de build/BUILD/Petari.map.
Les champs qui changent quand le binaire se réorganise sans que la fonction change sont masqués :
cible de B/BL, page d'ADRP, décalage 12 bits d'ADD/LDR/STR immédiats (souvent la suite d'un ADRP).
Limite connue : une constante modifiée seule dans un ADD/LDR immédiat, ou une donnée (chaîne, table), n'est pas vue.
"""
import hashlib, pathlib, re, struct, sys

RUN = pathlib.Path(__file__).resolve().parent
SYM = re.compile(r"^0x([0-9A-Fa-f]+)\t0x([0-9A-Fa-f]+)\t\[\s*(\d+)\] (.+)$")
OBJ = re.compile(r"^\[\s*(\d+)\] (.+)$")


def text_range(binary):
    """Adresse et décalage fichier de la section __TEXT,__text (Mach-O 64 bits, fichier mince ou universel)."""
    data = binary.read_bytes()
    off = 0
    if struct.unpack(">I", data[:4])[0] in (0xCAFEBABE,):  # universel : prendre la tranche arm64
        n = struct.unpack(">I", data[4:8])[0]
        for i in range(n):
            cpu, _, o, _, _ = struct.unpack(">iiIII", data[8 + 20 * i: 28 + 20 * i])
            if cpu == 0x0100000C:
                off = o
    magic, _, _, _, ncmds = struct.unpack("<IiiII", data[off:off + 20])
    assert magic == 0xFEEDFACF, "Mach-O 64 bits attendu"
    p = off + 32
    for _ in range(ncmds):
        cmd, size = struct.unpack("<II", data[p:p + 8])
        if cmd == 0x19:  # LC_SEGMENT_64
            nsect = struct.unpack("<I", data[p + 64:p + 68])[0]
            for s in range(nsect):
                q = p + 72 + 80 * s
                sect, seg = data[q:q + 16].rstrip(b"\0"), data[q + 16:q + 32].rstrip(b"\0")
                if sect == b"__text" and seg == b"__TEXT":
                    addr, sz, fo = struct.unpack("<QQI", data[q + 32:q + 52])
                    return data, addr, sz, off + fo
        p += size
    raise SystemExit("section __text introuvable")


def masque(code):
    out = bytearray()
    for i in range(0, len(code) - len(code) % 4, 4):
        w = struct.unpack("<I", code[i:i + 4])[0]
        if (w & 0x7C000000) == 0x14000000:      # B, BL
            w &= 0xFC000000
        elif (w & 0x1F000000) == 0x10000000:    # ADRP, ADR
            w &= 0x9F00001F
        elif (w & 0x3B000000) == 0x18000000:    # LDR littéral (relatif au PC)
            w &= 0xFF00001F
        elif (w & 0x7F800000) == 0x11000000:    # ADD immédiat (64 et 32 bits)
            w &= 0xFFC003FF
        elif (w & 0x3B000000) == 0x39000000:    # LDR/STR immédiat non signé
            w &= 0xFFC003FF
        out += struct.pack("<I", w)
    return bytes(out)


def empreinte(build):
    d = RUN / "build" / build
    data, taddr, tsize, tfo = text_range(d / "Petari.app/Contents/MacOS/Petari")
    objs, res, zone = {}, {}, None
    for line in open(d / "Petari.map", encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if line.startswith("# Object files:"):
            zone = "obj"; continue
        if line.startswith("# Symbols:"):
            zone = "sym"; continue
        if line.startswith("# Dead Stripped"):
            break
        if zone == "obj":
            m = OBJ.match(line)
            if m:
                # X.cpp.o (objet d'origine) et X.o (objet recompilé par patches.py) sont le même fichier source.
                objs[m.group(1)] = re.sub(r"\.cpp\.o$", ".o", pathlib.Path(m.group(2).split("(")[-1].rstrip(")")).name)
        elif zone == "sym":
            m = SYM.match(line)
            if not m:
                continue
            a, n = int(m.group(1), 16), int(m.group(2), 16)
            if not (taddr <= a < taddr + tsize) or n == 0:
                continue
            o = objs.get(m.group(3), "?")
            res[(o, m.group(4))] = masque(data[tfo + a - taddr: tfo + a - taddr + n])
    return res


def decalage_de_lignes(x, y):
    """Vrai si deux versions ne diffèrent que par des MOVZ dont l'immédiat bouge d'un même écart :
    le numéro de ligne (__LINE__) d'un journal ou d'une assertion, décalé par du code ajouté plus haut."""
    if len(x) != len(y):
        return False
    ecarts = set()
    for i in range(0, len(x), 4):
        u, v = struct.unpack("<I", x[i:i + 4])[0], struct.unpack("<I", y[i:i + 4])[0]
        if u == v:
            continue
        if (u & 0x7F800000) != 0x52800000 or (u & 0xFFE0001F) != (v & 0xFFE0001F):
            return False
        ecarts.add(((v >> 5) & 0xFFFF) - ((u >> 5) & 0xFFFF))
    return len(ecarts) == 1


def changements(a, b):
    ea, eb = empreinte(a), empreinte(b)
    for k in sorted(set(ea) | set(eb)):
        if k not in ea:
            yield k[0], k[1], "ajout"
        elif k not in eb:
            yield k[0], k[1], "retrait"
        elif ea[k] != eb[k]:
            yield k[0], k[1], "lignes" if decalage_de_lignes(ea[k], eb[k]) else "change"


def diff(a, b):
    for o, s, t in changements(a, b):
        print(f"{o}\t{s}\t{t}")


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[1] == "diff":
        diff(sys.argv[2], sys.argv[3])
    else:
        raise SystemExit(__doc__)
