from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import subprocess
import threading
import time
import traceback

from .state import State


def should_drain(store, key):
    row = store.session(key)
    return bool(row["stop_requested"] or time.time() >= row["config"]["deadline"])


def demo(store, key):
    """Deterministic control demonstration. No model and no game data."""
    row = store.session(key)
    saved = store.home / "demo-checkpoint.json"
    completed = json.loads(saved.read_text()).get("completed", 0) if saved.exists() else 0
    if completed >= 12:
        completed = 0
    store.update(key, result={"demo": True, "completed": completed, "total": 12, "tokens": 0})
    while completed < 12:
        if should_drain(store, key):
            return "paused", {"demo": True, "completed": completed, "total": 12, "tokens": 0}
        print(f"Démonstration : étape {completed + 1}/12 en cours.", flush=True)
        # Represents one indivisible unit: stop drains this unit, not the entire demo.
        time.sleep(2)
        completed += 1
        temporary = saved.with_suffix(".tmp")
        temporary.write_text(json.dumps({"completed": completed}))
        temporary.replace(saved)
        store.update(key, result={"demo": True, "completed": completed, "total": 12, "tokens": 0})
    return "completed", {"demo": True, "completed": completed, "total": 12, "tokens": 0}


def run_engine(store, key):
    config = store.session(key)["config"]
    import hashlib
    for name, expected in config.get("engine_fingerprint", {}).items():
        current = Path(config["root"]) / "orchestrator" / name
        if hashlib.sha256(current.read_bytes()).hexdigest() != expected:
            raise ValueError("Le moteur a changé depuis le lancement. Examiner puis relancer explicitement.")
    # This module deliberately adds control boundaries without editing the engine.
    from orchestrator.backend import Codex
    from orchestrator.core import Refused
    from orchestrator.engine import Engine, report

    home = Path(config["engine_home"])
    policy_path = Path(config["root"]) / "orchestration" / "policy.json"
    policy = dict(config["policy_data"]) if "policy_data" in config else (json.loads(policy_path.read_text()) if policy_path.exists() else {})
    policy.update(max_workers=config["workers"], max_run_calls=None,
                  max_task_calls=None, max_task_tokens=None, max_attempts=None)
    budget_lock = threading.Lock()
    counter = {"broken": False}

    class DailyStop(Refused):
        safe_stop = True

    class ControlledEngine(Engine):
        def model(self, engine_store, run, task, role, model, packet, workspace):
            store.update(key, engine_run=run)
            if should_drain(store, key):
                raise DailyStop("Arrêt propre à la limite de durée ou sur demande.")
            with budget_lock:
                if counter["broken"]:
                    raise Refused("Erreur de fournisseur : arrêt des nouveaux appels.")
            try:
                return super().model(engine_store, run, task, role, model, packet, workspace)
            except DailyStop:
                raise
            except Exception:
                # Persistent provider/network/config errors must not fan out through every task.
                with budget_lock:
                    counter["broken"] = True
                raise

        def work(self, run, task):
            # Covers a stop arriving while the coordinator was selecting a batch.
            if should_drain(store, key):
                return
            return super().work(run, task)

    # Calls are counted for reporting; elapsed time is the sole session budget.
    engine = ControlledEngine(Path(config["root"]), home, config["plan_data"], Codex(), policy)
    try:
        run = engine.run(activate=True, run_id=config.get("resume"))
    except DailyStop as exc:
        run = store.session(key).get("engine_run")
        result = report(home, run) if run else {}
        result["stop_reason"] = str(exc)
        # Pending tasks can resume; interrupted or blocked tasks need diagnosis.
        if any(t["state"] in {"working", "accepted", "applying", "blocked"} for t in result.get("tasks", [])):
            return "blocked", result
        return "paused", result
    result = report(home, run)
    if counter["broken"]:
        result["stop_reason"] = "Erreur fournisseur ou budget : diagnostiquer avant reprise."
        return "blocked", result
    return ("completed" if result["state"] == "completed" else "blocked"), result


def execute(home, key):
    store = State(home)
    row = store.session(key)
    if not row or row["state"] not in {"starting", "running", "draining"}:
        raise ValueError("Session absente ou déjà terminée.")
    store.update(key, pid=os.getpid(), state="draining" if row["stop_requested"] else "running")
    done = threading.Event()

    def heartbeat():
        while not done.wait(1):
            current = store.session(key)
            if not current or current["state"] not in {"starting", "running", "draining"}:
                return
            store.beat(key, should_drain(store, key))

    watcher = threading.Thread(target=heartbeat, daemon=True)
    watcher.start()
    caffeine = subprocess.Popen(["/usr/bin/caffeinate", "-i", "-w", str(os.getpid())],
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        state, result = demo(store, key) if row["config"]["mode"] == "demo" else run_engine(store, key)
        print(json.dumps(result, ensure_ascii=False, indent=2), flush=True)
        store.update(key, state=state, result=result, ended=time.time(), exit_code=0 if state in {"completed", "paused"} else 1)
        return 0 if state in {"completed", "paused"} else 1
    except Exception as exc:
        traceback.print_exc()
        store.update(key, state="failed", ended=time.time(), error=str(exc), exit_code=1)
        return 1
    finally:
        done.set()
        watcher.join(timeout=2)
        caffeine.terminate()
        caffeine.wait(timeout=3)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--home", type=Path, required=True)
    parser.add_argument("--session", required=True)
    args = parser.parse_args()
    raise SystemExit(execute(args.home, args.session))
