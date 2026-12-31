#!/usr/bin/python3
"""Déplace vers la Corbeille ce qui se régénère. Sans --go, n'affiche que le bilan."""
import datetime, os, pathlib, re, shutil, subprocess, sys, time

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
ROOTS = ["claude-run", "claude-tico/run", "claude-messages/run", "claude-lanceurs/run", "claude-fidelite/run",
         "claude-fidelite/run2", "claude-fidelite/parcours", "claude-audio/run118", "claude-audio/objets",
         "claude-audio/lift", "claude-audio/objets-test2"]
KEEP_RUNS = {"c94g-run", "cache-base"}
KEEP_BUILDS = {"c69", "c89", "c118", "c140", "c142", "c144"}
AGE = 3600
NEWEST_RUNS = 6
NEWEST_BUILDS = 6
GO = "--go" in sys.argv
STAMP = datetime.datetime.now().strftime("%Y%m%d-%H%M")
TRASH = pathlib.Path.home() / ".Trash" / f"galaxy2-menage-{STAMP}"
now = time.time()
moved = {"audio": 0, "stdout": 0, "cache": 0, "build": 0}
size = 0


def newest(path):
    best = path.stat().st_mtime
    for child in path.iterdir():
        try:
            best = max(best, child.stat().st_mtime)
        except OSError:
            pass
    return best


def move(path, kind):
    global size
    moved[kind] += 1
    if path.is_file():
        size += path.stat().st_size
    if GO:
        target = TRASH / path.relative_to(BASE)
        target.parent.mkdir(parents=True, exist_ok=True)
        os.rename(path, target)


def is_run(path):
    return (path / "stderr.log").exists()


for root in ROOTS:
    base = BASE / root
    if not base.is_dir():
        continue
    runs = sorted([p for p in base.rglob("*") if p.is_dir() and is_run(p)], key=newest, reverse=True)
    for rank, run in enumerate(runs):
        if rank < NEWEST_RUNS or run.name in KEEP_RUNS or now - newest(run) < AGE:
            continue
        for name, kind in (("audio.raw", "audio"), ("cache", "cache")):
            if (run / name).exists():
                move(run / name, kind)
        if not run.name.startswith("partie-") and (run / "stdout.log").exists():
            move(run / "stdout.log", "stdout")
    builds = base / "build"
    if builds.is_dir():
        apps = sorted([p for p in builds.iterdir() if (p / "Petari.app").is_dir()], key=lambda p: p.stat().st_mtime, reverse=True)
        for rank, build in enumerate(apps):
            if rank < NEWEST_BUILDS or now - build.stat().st_mtime < AGE:
                continue
            if root == "claude-run" and (build.name in KEEP_BUILDS or re.fullmatch(r"c14[5-9]|c1[5-9]\d", build.name)):
                continue
            move(build, "build")

print(moved, f"fichiers simples {size / 1e9:.1f} Go (clones comptés plusieurs fois)")
if GO:
    print(TRASH)
