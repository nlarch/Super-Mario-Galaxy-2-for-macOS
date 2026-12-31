from __future__ import annotations

import json
import sqlite3
import time
from pathlib import Path

ACTIVE = {"starting", "running", "draining"}


class State:
    """The cockpit owns this database; the engine keeps its own database."""

    def __init__(self, home: Path):
        self.home = home
        home.mkdir(parents=True, exist_ok=True)
        with self.connect() as db:
            db.executescript("""
                PRAGMA journal_mode=WAL;
                CREATE TABLE IF NOT EXISTS sessions (
                    id TEXT PRIMARY KEY, state TEXT NOT NULL, config TEXT NOT NULL,
                    created REAL NOT NULL, ended REAL, heartbeat REAL,
                    pid INTEGER, engine_run TEXT, result TEXT, error TEXT,
                    stop_requested INTEGER DEFAULT 0, exit_code INTEGER);
                CREATE TABLE IF NOT EXISTS preferences (id INTEGER PRIMARY KEY, data TEXT);
            """)

    def connect(self):
        db = sqlite3.connect(self.home / "control.sqlite", timeout=15)
        db.row_factory = sqlite3.Row
        return db

    @staticmethod
    def unpack(row):
        if row is None:
            return None
        result = dict(row)
        result["config"] = json.loads(result["config"])
        result["result"] = json.loads(result["result"]) if result["result"] else None
        return result

    def create(self, key: str, config: dict):
        with self.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            if db.execute("SELECT 1 FROM sessions WHERE state IN ('starting','running','draining')").fetchone():
                raise ValueError("Une session est déjà active.")
            db.execute("INSERT INTO sessions(id,state,config,created,heartbeat) VALUES(?,?,?,?,?)",
                       (key, "starting", json.dumps(config), time.time(), time.time()))
            db.execute("INSERT OR REPLACE INTO preferences VALUES(1,?)", (json.dumps(config),))

    def update(self, key: str, **values):
        allowed = {"state", "ended", "heartbeat", "pid", "engine_run", "result", "error",
                   "stop_requested", "exit_code"}
        if not values or not set(values) <= allowed:
            raise ValueError("Mise à jour invalide.")
        if "result" in values:
            values["result"] = json.dumps(values["result"], ensure_ascii=False)
        with self.connect() as db:
            db.execute("UPDATE sessions SET " + ",".join(k + "=?" for k in values) + " WHERE id=?",
                       (*values.values(), key))

    def session(self, key: str):
        with self.connect() as db:
            return self.unpack(db.execute("SELECT * FROM sessions WHERE id=?", (key,)).fetchone())

    def beat(self, key: str, drain: bool):
        # A late heartbeat must never resurrect a finished/interrupted session.
        with self.connect() as db:
            db.execute("UPDATE sessions SET heartbeat=?, state=CASE WHEN ? THEN 'draining' ELSE state END, "
                       "stop_requested=CASE WHEN ? THEN 1 ELSE stop_requested END "
                       "WHERE id=? AND ended IS NULL AND state IN ('starting','running','draining')",
                       (time.time(), drain, drain, key))

    def request_stop(self, key: str):
        with self.connect() as db:
            return bool(db.execute("UPDATE sessions SET stop_requested=1,state='draining' WHERE id=? "
                                   "AND ended IS NULL AND state IN ('starting','running','draining')", (key,)).rowcount)

    def latest(self):
        with self.connect() as db:
            return self.unpack(db.execute("SELECT * FROM sessions ORDER BY created DESC LIMIT 1").fetchone())

    def history(self):
        with self.connect() as db:
            return [self.unpack(r) for r in db.execute("SELECT * FROM sessions ORDER BY created DESC LIMIT 10")]

    def preferences(self):
        with self.connect() as db:
            row = db.execute("SELECT data FROM preferences WHERE id=1").fetchone()
            return json.loads(row[0]) if row else {}
