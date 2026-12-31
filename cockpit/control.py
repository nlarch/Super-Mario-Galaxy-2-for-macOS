from __future__ import annotations

import hashlib
import json
import os
from pathlib import Path
import shutil
import signal
import sqlite3
import subprocess
import sys
import threading
import time
import uuid

from .state import ACTIVE, State


def process_command(pid: int) -> str:
    try:
        return subprocess.check_output(["/bin/ps", "-p", str(pid), "-o", "command="], text=True,
                                       timeout=3).strip()
    except (subprocess.SubprocessError, OSError):
        return ""


def runner_alive(session: dict) -> bool:
    pid = session.get("pid")
    return bool(pid and f"--session {session['id']}" in process_command(pid)
                and "cockpit.runner" in process_command(pid))


def kill_tree(pid: int):
    """Only descendants of the verified owned runner; never kill by executable name."""
    output = subprocess.check_output(["/bin/ps", "-axo", "pid=,ppid="], text=True, timeout=5)
    pairs = [tuple(map(int, line.split())) for line in output.splitlines() if line.strip()]
    owned, order = {pid}, [pid]
    while True:
        added = [p for p, parent in pairs if parent in owned and p not in owned]
        if not added:
            break
        owned.update(added)
        order.extend(added)
    for sig in (signal.SIGTERM, signal.SIGKILL):
        for child in reversed(order):
            try:
                os.kill(child, sig)
            except ProcessLookupError:
                pass
        if sig == signal.SIGTERM:
            time.sleep(0.3)


class Controller:
    def __init__(self, root: Path, home: Path):
        self.root, self.home = root.resolve(), home.resolve()
        self.store = State(self.home)
        self.guard = threading.RLock()
        self.children = {}

    def recover(self):
        latest = self.store.latest()
        if latest and latest["state"] in ACTIVE:
            # A startup crash can leave a not-yet-spawned record. Never replay it.
            if not runner_alive(latest) and time.time() - latest["created"] > 8:
                self.store.update(latest["id"], state="interrupted", ended=time.time(),
                                  error="Processus interrompu. Les résultats sont conservés ; reprise explicite nécessaire.")

    def plans(self):
        plans = []
        folder = self.root / "orchestration" / "plans"
        for path in sorted(folder.glob("*.json")):
            try:
                from orchestrator.core import validate_plan
                raw = path.read_bytes()
                plan = json.loads(raw)
                validate_plan(plan)
                if plan.get("cockpit", {}).get("ready") is not True:
                    continue
                plans.append({"id": path.stem, "title": plan["milestone"].get("title", plan["milestone"].get("id", path.stem)),
                              "acceptance": plan["milestone"]["acceptance"], "tasks": len(plan["tasks"]),
                              "agent_roles": sorted({t.get("agent_role", "reconstruction") for t in plan["tasks"]}),
                              "sha256": hashlib.sha256(raw).hexdigest()})
            except (OSError, ValueError, ImportError, KeyError, RuntimeError):
                continue
        return plans

    def engine_status(self, session):
        if not session or not session.get("engine_run"):
            return None
        path = Path(session["config"]["engine_home"]) / "state.sqlite"
        if not path.is_file():
            return None
        try:
            # Read only: dashboard never mutates the engine's task registry.
            db = sqlite3.connect(path.as_uri() + "?mode=ro", uri=True, timeout=1)
            db.row_factory = sqlite3.Row
            run = session["engine_run"]
            tasks = [dict(r) for r in db.execute("SELECT id,state,attempts,tier,spent,unknown,detail FROM tasks WHERE run=? ORDER BY id", (run,))]
            events = [dict(r) for r in db.execute("SELECT task,kind,at FROM events WHERE run=? ORDER BY seq DESC LIMIT 12", (run,))]
            usage = [json.loads(r[0]).get("usage") for r in db.execute("SELECT data FROM events WHERE run=? AND kind='model_completed' AND at>=?", (run, session["created"]))]
            calls = db.execute("SELECT COUNT(*) FROM events WHERE run=? AND kind='model_started' AND at>=?", (run, session["created"])).fetchone()[0]
            db.close()
            known = [u for u in usage if isinstance(u, dict) and isinstance(u.get("input_tokens"), int)
                     and isinstance(u.get("output_tokens"), int)]
            return {"tasks": tasks, "events": events, "calls": calls,
                    "tokens": sum(u["input_tokens"] + u["output_tokens"] for u in known) if known else None,
                    "unknown_usage": calls - len(known), "active": sum(t["state"] == "working" for t in tasks),
                    "integrated": sum(t["state"] == "integrated" for t in tasks),
                    "blocked": sum(t["state"] == "blocked" for t in tasks)}
        except (sqlite3.Error, ValueError, KeyError):
            return None

    def status(self):
        with self.guard:
            for key, process in list(self.children.items()):
                if process.poll() is not None:
                    self.children.pop(key)
            self.recover()
            latest = self.store.latest()
            engine_ready = (self.root / "orchestrator" / "engine.py").is_file()
            return {"session": latest, "engine": self.engine_status(latest), "plans": self.plans(),
                    "history": [{k: row[k] for k in ("id", "state", "created", "ended", "error", "config")}
                                for row in self.store.history()],
                    "preferences": self.store.preferences(), "engine_ready": engine_ready,
                    "server_pid": os.getpid(), "root": str(self.root), "home": str(self.home)}

    def start(self, request: dict):
        with self.guard:
            self.recover()
            mode = request.get("mode", "codex")
            if mode not in {"codex", "demo"}:
                raise ValueError("Mode inconnu.")
            hours = float(request.get("hours", 8))
            workers = int(request.get("workers", 2))
            if not 0 < hours <= 12 or not 1 <= workers <= 2:
                raise ValueError("Limites invalides : 0–12 h, 1–2 travailleurs.")
            config = {"mode": mode, "hours": hours, "workers": workers,
                      "root": str(self.root), "deadline": time.time() + hours * 3600}
            prior = self.store.latest()
            if mode == "codex":
                plans = {p["id"]: p for p in self.plans()}
                name = request.get("plan")
                if name not in plans:
                    raise ValueError("Aucun objectif prêt sélectionné. Une tâche doit avoir ses références et validateurs avant le lancement.")
                if not shutil.which("codex"):
                    raise ValueError("Codex CLI absent du service. Réinstaller le raccourci après configuration du PATH.")
                plan_path = self.root / "orchestration" / "plans" / (name + ".json")
                config.update(plan=name, plan_sha256=plans[name]["sha256"],
                              plan_data=json.loads(plan_path.read_text()),
                              engine_home=str(self.home.parent / "orchestrator"))
                policy = self.root / "orchestration" / "policy.json"
                config["policy_data"] = json.loads(policy.read_text()) if policy.exists() else {}
                config["engine_fingerprint"] = {name: hashlib.sha256((self.root / "orchestrator" / name).read_bytes()).hexdigest()
                                                for name in ("core.py", "engine.py", "backend.py", "tools.py")}
                if prior and prior["config"].get("mode") == mode and prior["config"].get("plan_sha256") == config["plan_sha256"]:
                    if prior["state"] == "completed":
                        raise ValueError("Cet objectif est déjà terminé. Préparer le suivant plutôt que rejouer les tâches validées.")
                    if prior["state"] in {"blocked", "failed"}:
                        raise ValueError("Un blocage reste à résoudre. Examiner le bilan et préparer une reprise dans le moteur ; aucun rejeu silencieux.")
                    if prior["state"] == "interrupted":
                        raise ValueError("La session précédente a été interrompue. Examiner les tâches avant reprise ; aucun rejeu automatique.")
                    if prior["state"] == "paused" and prior.get("engine_run"):
                        config["resume"] = prior["engine_run"]
            else:
                config.update(plan="demo", engine_home="", title="Test du pilotage · aucune IA et aucun code du jeu")
            key = uuid.uuid4().hex[:16]
            config["session_home"] = str(self.home / "sessions" / key)
            folder = Path(config["session_home"])
            folder.mkdir(parents=True)
            self.store.create(key, config)
            try:
                with (folder / "runner.log").open("ab") as log:
                    process = subprocess.Popen([sys.executable, "-S", "-m", "cockpit.runner", "--home", str(self.home),
                                                "--session", key], cwd=self.root, stdin=subprocess.DEVNULL,
                                               stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
                self.children[key] = process
                self.store.update(key, pid=process.pid)
            except Exception as exc:
                self.store.update(key, state="failed", ended=time.time(), error=str(exc))
                raise
            return {"session": key}

    def stop(self, immediate=False):
        with self.guard:
            current = self.store.latest()
            if not current or current["state"] not in ACTIVE:
                return {"stopped": True}
            if not self.store.request_stop(current["id"]):
                return {"stopped": True}
            if immediate:
                if runner_alive(current):
                    kill_tree(current["pid"])
                self.store.update(current["id"], state="interrupted", ended=time.time(),
                                  error="Arrêt immédiat. Examiner les tâches interrompues avant reprise.")
            return {"stopped": immediate, "draining": not immediate}

    def log(self):
        row = self.store.latest()
        if not row:
            return "Aucune session lancée."
        path = Path(row["config"]["session_home"]) / "runner.log"
        if not path.is_file():
            return "Le journal n’est pas encore disponible."
        with path.open("rb") as f:
            f.seek(max(0, path.stat().st_size - 24000))
            return f.read().decode("utf-8", "replace")
