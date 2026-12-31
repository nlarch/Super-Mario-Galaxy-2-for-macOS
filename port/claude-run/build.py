#!/usr/bin/python3
"""Cycle court : recompile les fichiers modifiés, refait le lien, prépare l'app.

Usage : build.py NOM [unite ...]
Chaque unité décrite dans units.json est compilée vers build/<unité>.o et
remplace son objet d'origine dans la commande de lien de la V111.
"""
import json
import os
import pathlib
import shutil
import subprocess
import sys
import time

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
RUN = BASE / "claude-run"
PACKAGE = (BASE / "orchestrator/direct-team-20261015/work/takobo-family-expansion-v1/"
           "root-integration-v1/private-run-v111/package-v1/Petari.app")


def compile_unit(unit):
    recipe = json.load(open(RUN / unit["recipe"]))
    argv, cwd = list(recipe["argv"]), recipe["cwd"]
    out = RUN / "build" / f"{unit['name']}.o"
    clean, skip = [], 0
    for i, token in enumerate(argv):
        if skip:
            skip -= 1
            continue
        if token == "-Xclang" and argv[i + 1] == "-fdump-record-layouts":
            skip = 1
            continue
        if token in ("-MMD",):
            continue
        if token in ("-MF", "-MT"):
            skip = 1
            continue
        if token == "-Werror=return-type":
            continue
        clean.append(token)
    clean = [str(RUN / unit["source"]) if t.endswith(".cpp") else t for t in clean]
    clean[clean.index("-o") + 1] = str(out)
    if unit.get("include"):
        clean.insert(3, "-I" + unit["include"])
    if unit.get("extra_include"):
        clean.insert(3, "-I" + unit["extra_include"])
    start = time.time()
    done = subprocess.run(clean, cwd=cwd, capture_output=True, text=True, errors="replace")
    errors = [line for line in done.stderr.splitlines() if " error: " in line][:6]
    print(f"{unit['name']}: rc={done.returncode} {time.time() - start:.0f}s")
    for line in errors:
        print("  ", line[-150:])
    if done.returncode:
        sys.exit(1)
    return out


def main():
    name = sys.argv[1]
    units = {u["name"]: u for u in json.load(open(RUN / "units.json"))}
    link = json.load(open(RUN / "link-base.json"))
    command, cwd = list(link["command"]), link["cwd"]
    for key in sys.argv[2:]:
        unit = units[key]
        built = compile_unit(unit)
        if unit.get("add"):
            command.insert(3, str(built))
            continue
        hits = [i for i, t in enumerate(command) if t.endswith("/" + unit["object"])]
        if len(hits) != 1:
            sys.exit(f"objet {unit['object']} trouvé {len(hits)} fois dans le lien")
        command[hits[0]] = str(built)
    app = RUN / "build" / name / "Petari.app"
    if app.exists():
        shutil.rmtree(app)
    app.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(["/bin/cp", "-c", "-R", str(PACKAGE), str(app)], check=True)
    binary = app / "Contents/MacOS/Petari"
    binary.unlink()
    command[command.index("-o") + 1] = str(binary)
    mapped = RUN / "build" / name / "Petari.map"
    command = [f"-Wl,-map,{mapped}" if t.startswith("-Wl,-map,") else t for t in command]
    start = time.time()
    done = subprocess.run(command, cwd=cwd, capture_output=True, text=True, errors="replace")
    print(f"lien: rc={done.returncode} {time.time() - start:.1f}s")
    for line in done.stderr.splitlines()[-8:]:
        print("  ", line[-170:])
    if done.returncode:
        sys.exit(1)
    print(app)


if __name__ == "__main__":
    main()
