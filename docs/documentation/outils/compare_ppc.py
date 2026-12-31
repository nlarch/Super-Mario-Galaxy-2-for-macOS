#!/usr/bin/python3
"""Compare les fonctions d'un objet PowerPC CodeWarrior aux octets du DOL original.

Seuls les champs remplis par le lieur sont masqués, d'après les relocations de
l'objet : cibles d'appel, moitiés d'adresse et accès small data. Tout le reste
doit être identique. Aucun résultat n'est déduit quand une donnée manque.

Usage :
  compare_ppc.py objet.o --dol main.dol --extents extents.json [--show N]
  compare_ppc.py objet.o --dol main.dol --symbols symbols.txt [--show N]
"""
import argparse
import difflib
import json
import re
import struct
import sys

SHT_SYMTAB, SHT_RELA = 2, 4
STT_FUNC = 2
R_PPC_ADDR32, R_PPC_ADDR16_LO, R_PPC_ADDR16_HI, R_PPC_ADDR16_HA = 1, 4, 5, 6
R_PPC_REL24, R_PPC_REL14, R_PPC_EMB_SDA21 = 10, 11, 109
MASK_BY_RELOC = {
    R_PPC_ADDR32: 0x00000000,
    R_PPC_ADDR16_LO: 0xFFFF0000,
    R_PPC_ADDR16_HI: 0xFFFF0000,
    R_PPC_ADDR16_HA: 0xFFFF0000,
    R_PPC_REL24: 0xFC000003,
    R_PPC_REL14: 0xFFFF0003,
    R_PPC_EMB_SDA21: 0xFFE00000,
}


def read_elf(path):
    data = open(path, "rb").read()
    if data[:6] != b"\x7fELF\x01\x02":
        sys.exit(f"{path} : pas un ELF32 big-endian")
    shoff = struct.unpack(">I", data[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", data[0x2E:0x34])
    sections = []
    for i in range(shnum):
        fields = struct.unpack(">10I", data[shoff + i * shentsize: shoff + i * shentsize + 40])
        sections.append(dict(zip(
            ("name", "type", "flags", "addr", "off", "size", "link", "info", "align", "entsize"),
            fields)))
    names = sections[shstrndx]
    for s in sections:
        end = data.index(b"\0", names["off"] + s["name"])
        s["title"] = data[names["off"] + s["name"]:end].decode("latin1")

    symbols, by_index = {}, {}
    for s in sections:
        if s["type"] != SHT_SYMTAB:
            continue
        strtab = sections[s["link"]]
        for i in range(s["size"] // 16):
            nm, value, size, info, _, shndx = struct.unpack(
                ">IIIBBH", data[s["off"] + i * 16: s["off"] + i * 16 + 16])
            end = data.index(b"\0", strtab["off"] + nm)
            name = data[strtab["off"] + nm:end].decode("latin1")
            by_index[i] = name
            if info & 0xF == STT_FUNC and name and 0 < shndx < len(sections):
                symbols[name] = (shndx, value, size)

    masks = {}  # (index de section, offset) -> masque
    unknown = set()
    for s in sections:
        if s["type"] != SHT_RELA:
            continue
        for i in range(s["size"] // 12):
            offset, info, _ = struct.unpack(
                ">IIi", data[s["off"] + i * 12: s["off"] + i * 12 + 12])
            kind = info & 0xFF
            if kind not in MASK_BY_RELOC:
                unknown.add(kind)
                continue
            masks[(s["info"], offset & ~3)] = MASK_BY_RELOC[kind]
    if unknown:
        print(f"relocations non gérées : {sorted(unknown)}")
    return data, sections, symbols, masks


def dol_reader(path):
    dol = open(path, "rb").read()
    offsets = struct.unpack(">18I", dol[0:72])
    addresses = struct.unpack(">18I", dol[72:144])
    sizes = struct.unpack(">18I", dol[144:216])

    def read(address, length):
        for off, start, size in zip(offsets, addresses, sizes):
            if size and start <= address and address + length <= start + size:
                return dol[off + address - start: off + address - start + length]
        return None
    return read


def load_targets(args):
    targets = {}
    if args.extents:
        for item in json.load(open(args.extents)):
            targets[item["name"]] = (int(item["address"], 16), int(item["size"]))
    if args.symbols:
        pattern = re.compile(r"^(\S+) = \.text:0x([0-9A-Fa-f]+);.*type:function.*size:0x([0-9A-Fa-f]+)")
        for line in open(args.symbols, errors="replace"):
            found = pattern.match(line)
            if found:
                targets[found.group(1)] = (int(found.group(2), 16), int(found.group(3), 16))
    return targets


def words(raw):
    return list(struct.unpack(f">{len(raw) // 4}I", raw[: len(raw) // 4 * 4]))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("object")
    parser.add_argument("--dol", required=True)
    parser.add_argument("--extents")
    parser.add_argument("--symbols")
    parser.add_argument("--show", type=int, default=0, help="différences affichées par fonction")
    parser.add_argument("--only", help="ne garder que les noms contenant ce texte")
    args = parser.parse_args()

    data, sections, symbols, masks = read_elf(args.object)
    read = dol_reader(args.dol)
    targets = load_targets(args)

    exact = compared = 0
    matched_bytes = total_bytes = 0
    rows, absent = [], []
    for name, (address, tsize) in sorted(targets.items(), key=lambda kv: kv[1][0]):
        if args.only and args.only not in name:
            continue
        if name not in symbols:
            absent.append(name)
            continue
        shndx, value, size = symbols[name]
        section = sections[shndx]
        raw = data[section["off"] + value: section["off"] + value + size]
        target = read(address, tsize)
        if target is None:
            rows.append((name, address, size, tsize, None))
            continue
        ours = words(raw)
        theirs = words(target)
        mask = [masks.get((shndx, value + i * 4), 0xFFFFFFFF) for i in range(len(ours))]
        ours_m = [w & m for w, m in zip(ours, mask)]
        theirs_m = [theirs[i] & mask[i] if i < len(mask) else theirs[i] for i in range(len(theirs))]
        same = sum(block.size for block in difflib.SequenceMatcher(
            None, ours_m, theirs_m, autojunk=False).get_matching_blocks())
        longest = max(len(ours), len(theirs))
        full = size == tsize and ours_m == theirs_m
        compared += 1
        exact += full
        matched_bytes += same * 4
        total_bytes += longest * 4
        rows.append((name, address, size, tsize, 100.0 * same / longest if longest else 100.0))
        if args.show and not full:
            print(f"-- {name}")
            shown = 0
            for i in range(longest):
                a = ours_m[i] if i < len(ours_m) else None
                b = theirs_m[i] if i < len(theirs_m) else None
                if a != b and shown < args.show:
                    fa = "--------" if a is None else f"{a:08x}"
                    fb = "--------" if b is None else f"{b:08x}"
                    print(f"   +0x{i * 4:03x} compilé {fa}  jeu {fb}")
                    shown += 1

    for name, address, size, tsize, pct in rows:
        state = "n/a" if pct is None else f"{pct:6.1f} %"
        print(f"{address:08x} {size:5d}/{tsize:5d} o {state}  {name}")
    if absent:
        print(f"absentes de l'objet ({len(absent)}) : {', '.join(absent[:12])}")
    if total_bytes:
        print(f"BILAN fonctions exactes {exact}/{compared}, octets correspondants "
              f"{matched_bytes}/{total_bytes} = {100.0 * matched_bytes / total_bytes:.1f} %")


if __name__ == "__main__":
    main()
