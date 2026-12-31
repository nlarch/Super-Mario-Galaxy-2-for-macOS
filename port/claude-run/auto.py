#!/usr/bin/python3
"""Relance le jeu en sautant chaque type qui bloque, jusqu'au bout du placement.

Produit la carte de ce qui empêche le niveau de se charger : un type, sa raison.
Usage : auto.py APP NB_MAX
"""
import json
import pathlib
import re
import subprocess
import sys

RUN = pathlib.Path.home() / "Library/Application Support/galaxy2-lab/claude-run"
APP, LIMIT = sys.argv[1], int(sys.argv[2])
blockers = []


def run_once(index):
    label = f"auto-{index}"
    skip = (RUN / "skip.txt").read_text().strip()
    done = subprocess.run(
        ["/bin/zsh", str(RUN / "run.sh"), label, APP, "40", "PETARI_DIAG_PLACEMENT=1",
         f"PETARI_DIAG_SKIP={skip}"], capture_output=True, text=True, errors="replace")
    folder = RUN / label
    err = (folder / "stderr.log").read_bytes().decode("latin1")
    out = (folder / "stdout.log").read_bytes().decode("latin1")
    inits = re.findall(r"\[diag-(init|done)\] (\S+)", err)
    last = inits[-1] if inits else (None, None)
    panic = re.search(r"last panic: (.*?)(?: in \"|$)", err, re.M)
    crash = re.search(r"^signal: (\S+ \(\d+\))", err, re.M)
    sample = folder / "sample.txt"
    created = sum(1 for kind, _ in inits if kind == "done")
    finished = "source composition placement returned" in out
    return {
        "index": index, "created": created, "finished": finished,
        "last": last[1], "open": last[0] == "init",
        "panic": panic.group(1)[:140] if panic else None,
        "signal": crash.group(1) if crash else None,
        "hang": sample.exists(), "folder": label,
    }


def main():
    for index in range(LIMIT):
        state = run_once(index)
        print(json.dumps(state, ensure_ascii=False), flush=True)
        if state["finished"]:
            print("PLACEMENT COMPLET", flush=True)
            break
        if not state["open"] or not state["last"]:
            print("ARRET HORS PLACEMENT", flush=True)
            break
        blockers.append({"type": state["last"], "panic": state["panic"],
                         "signal": state["signal"], "hang": state["hang"]})
        skip = (RUN / "skip.txt").read_text().strip()
        (RUN / "skip.txt").write_text(f"{skip},{state['last']}" if skip else state["last"])
        json.dump(blockers, open(RUN / "bloqueurs.json", "w"), ensure_ascii=False, indent=1)
        if index > 3:
            import shutil
            shutil.rmtree(RUN / f"auto-{index - 4}", ignore_errors=True)


if __name__ == "__main__":
    main()
