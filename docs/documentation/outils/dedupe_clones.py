#!/usr/bin/python3
"""Inventorie les fichiers identiques et, sur demande, leur fait partager leurs blocs.

Par défaut, lecture seule : le script écrit un rapport JSON. Avec --apply, chaque
copie devient un clone APFS du premier fichier du groupe. Le contenu, les droits
et les dates restent identiques, et chaque clone est revérifié par SHA-256 avant
de remplacer l'original. Aucun fichier ne disparaît.

Usage : dedupe_clones.py RACINE RAPPORT.json [--min-mo 1] [--apply] [--limite-go N]
"""
import argparse
import collections
import fcntl
import hashlib
import json
import os
import shutil
import stat
import struct
import subprocess
import sys
import time

F_LOG2PHYS = 49


def sha256(path):
    digest = hashlib.sha256()
    with open(path, "rb") as handle:
        for block in iter(lambda: handle.read(1 << 20), b""):
            digest.update(block)
    return digest.hexdigest()


def physical_offset(path):
    """Position du premier bloc : deux fichiers déjà clonés la partagent."""
    with open(path, "rb") as handle:
        raw = fcntl.fcntl(handle.fileno(), F_LOG2PHYS, bytes(20))
    return struct.unpack("<Iqq", raw)[2]


def free_bytes(path):
    return shutil.disk_usage(path).free


def scan(root, minimum):
    by_size = collections.defaultdict(list)
    for folder, subdirs, files in os.walk(root):
        subdirs[:] = [d for d in subdirs if d != ".git"]
        for name in files:
            path = os.path.join(folder, name)
            try:
                info = os.lstat(path)
            except OSError:
                continue
            if stat.S_ISREG(info.st_mode) and info.st_size >= minimum and info.st_nlink == 1:
                by_size[info.st_size].append(path)
    groups = []
    for size, paths in by_size.items():
        if len(paths) < 2:
            continue
        by_hash = collections.defaultdict(list)
        for path in paths:
            try:
                by_hash[sha256(path)].append(path)
            except OSError as error:
                print(f"illisible, ignoré : {path} ({error})", file=sys.stderr)
        for digest, same in by_hash.items():
            if len(same) < 2:
                continue
            offsets = {}
            for path in same:
                offsets.setdefault(physical_offset(path), []).append(path)
            groups.append({
                "sha256": digest,
                "size": size,
                "copies": len(same),
                "distinct_extents": len(offsets),
                "reclaimable": size * (len(offsets) - 1),
                "paths": sorted(same),
            })
    groups.sort(key=lambda g: g["reclaimable"], reverse=True)
    return groups


def apply_group(group):
    source = group["paths"][0]
    source_offset = physical_offset(source)
    done = 0
    for target in group["paths"][1:]:
        if physical_offset(target) == source_offset:
            continue
        before = os.stat(target)
        temporary = f"{target}.clone-{os.getpid()}"
        subprocess.run(["/bin/cp", "-c", "-p", source, temporary], check=True)
        if sha256(temporary) != group["sha256"] or sha256(target) != group["sha256"]:
            os.remove(temporary)
            raise RuntimeError(f"empreinte inattendue, arrêt : {target}")
        os.chmod(temporary, stat.S_IMODE(before.st_mode))
        os.utime(temporary, ns=(before.st_atime_ns, before.st_mtime_ns))
        os.replace(temporary, target)
        done += 1
    return done


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("root")
    parser.add_argument("report")
    parser.add_argument("--min-mo", type=float, default=1.0)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--limite-go", type=float, default=0.0,
                        help="arrêter quand ce volume estimé a été traité")
    args = parser.parse_args()

    start = time.time()
    groups = scan(args.root, int(args.min_mo * 1048576))
    total = sum(g["reclaimable"] for g in groups)
    report = {
        "root": args.root,
        "seconds_scan": round(time.time() - start, 1),
        "groups": len(groups),
        "files": sum(g["copies"] for g in groups),
        "reclaimable_bytes": total,
        "top": [{k: g[k] for k in ("size", "copies", "distinct_extents", "reclaimable", "sha256")}
                | {"example": g["paths"][0]} for g in groups[:25]],
    }
    print(f"groupes {report['groups']}, fichiers {report['files']}, "
          f"récupérable {total / 1073741824:.2f} Go, scan {report['seconds_scan']} s")

    if args.apply:
        before = free_bytes(args.root)
        replaced = handled = 0
        for group in groups:
            if not group["reclaimable"]:
                continue
            replaced += apply_group(group)
            handled += group["reclaimable"]
            if args.limite_go and handled >= args.limite_go * 1073741824:
                break
        report["replaced_files"] = replaced
        report["free_before"] = before
        report["free_after"] = free_bytes(args.root)
        print(f"clones créés {replaced}, libre {before / 1073741824:.2f} "
              f"puis {report['free_after'] / 1073741824:.2f} Go")

    with open(args.report, "w") as handle:
        json.dump(report, handle, ensure_ascii=False, indent=1)


if __name__ == "__main__":
    main()
