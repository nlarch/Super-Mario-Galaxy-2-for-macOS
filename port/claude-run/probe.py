#!/usr/bin/python3
"""Réactive chaque type sauté, un à la fois, et note ce qui se passe.

Usage : probe.py APP
"""
import json
import pathlib
import re
import shutil
import subprocess
import sys

RUN = pathlib.Path.home() / "Library/Application Support/galaxy2-lab/claude-run"
APP = sys.argv[1]
skip = (RUN / "skip.txt").read_text().strip().split(",")
results = []
for name in skip:
    others = ",".join(n for n in skip if n != name)
    label = "probe-run"
    shutil.rmtree(RUN / label, ignore_errors=True)
    subprocess.run(["/bin/zsh", str(RUN / "run.sh"), label, APP, "34", "PETARI_DIAG_PLACEMENT=1",
                    f"PETARI_DIAG_SKIP={others}"], capture_output=True)
    err = (RUN / label / "stderr.log").read_bytes().decode("latin1")
    created = len(re.findall(rf"\[diag-done\] {re.escape(name)} ", err))
    ticks = re.findall(r"\[diag-stat\] tick=(\d+)", err)
    panic = re.search(r"last panic: (.*?)(?: in \"|$)", err, re.M)
    signal = re.search(r"^signal: (\S+)", err, re.M)
    frames = re.findall(r"^\d+ +Petari +0x[0-9a-f]+ (\S+)", err, re.M)[2:5]
    row = {"type": name, "crees": created, "tic": int(ticks[-1]) if ticks else 0,
           "signal": signal.group(1) if signal else None,
           "panic": panic.group(1)[:110] if panic else None, "pile": frames}
    results.append(row)
    print(json.dumps(row, ensure_ascii=False), flush=True)
    json.dump(results, open(RUN / "probe.json", "w"), ensure_ascii=False, indent=1)
