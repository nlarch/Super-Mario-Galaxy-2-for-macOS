from pathlib import Path
import json
import os
import tempfile
import time
import unittest
from unittest.mock import patch

from cockpit.control import Controller
from cockpit.runner import run_engine
from cockpit.state import ACTIVE, State

ROOT = Path(__file__).resolve().parents[2]


class ControlsTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="galaxy2-cockpit-test-")
        self.home = Path(self.temp.name) / "cockpit"
        self.control = Controller(ROOT, self.home)

    def tearDown(self):
        row = self.control.store.latest()
        if row and row["state"] in ACTIVE:
            self.control.stop(immediate=True)
        for process in self.control.children.values():
            process.wait(timeout=5)
        self.temp.cleanup()

    def until(self, predicate, timeout=7):
        deadline = time.time() + timeout
        while time.time() < deadline:
            row = self.control.store.latest()
            if predicate(row):
                return row
            time.sleep(.05)
        self.fail("Timed out: " + repr(self.control.store.latest()))

    def test_one_session_only_and_drain(self):
        self.control.start({"mode": "demo", "hours": .001})
        self.until(lambda row: row["state"] == "running")
        with self.assertRaisesRegex(ValueError, "déjà active"):
            self.control.start({"mode": "demo"})
        self.control.stop()
        row = self.until(lambda row: row["state"] not in ACTIVE)
        self.assertEqual(row["state"], "paused")
        self.assertLessEqual(row["result"]["completed"], 1)
        self.assertEqual(row["exit_code"], 0)

    def test_deadline_and_persistent_resume(self):
        self.control.start({"mode": "demo", "hours": .0001})
        row = self.until(lambda row: row["state"] not in ACTIVE)
        self.assertEqual(row["state"], "paused")
        completed = row["result"]["completed"]
        self.assertEqual(completed, 1)
        # Recreating the controller does not replay work. Explicit Start resumes it.
        for process in self.control.children.values():
            process.wait(timeout=5)
        self.control = Controller(ROOT, self.home)
        self.assertEqual(self.control.status()["session"]["result"]["completed"], completed)
        self.control.start({"mode": "demo", "hours": .0001})
        resumed = self.until(lambda row: row["state"] not in ACTIVE)
        self.assertEqual(resumed["result"]["completed"], completed + 1)

    def test_live_runner_survives_controller_recreation(self):
        self.control.start({"mode": "demo", "hours": .001})
        self.until(lambda row: row["state"] == "running")
        other = Controller(ROOT, self.home)
        other.recover()
        self.assertEqual(other.store.latest()["state"], "running")
        other.stop()
        self.until(lambda row: row["state"] == "paused")

    def test_recovery_never_relaunches_lost_runner(self):
        self.control.store.create("lost", {"mode": "demo"})
        with self.control.store.connect() as db:
            db.execute("UPDATE sessions SET created=? WHERE id='lost'", (time.time() - 20,))
        self.control.recover()
        self.assertEqual(self.control.store.latest()["state"], "interrupted")
        self.assertEqual(len(self.control.store.history()), 1)

    def test_late_heartbeat_and_stop_do_not_resurrect_finished_session(self):
        self.control.store.create("finished", {"mode": "demo"})
        self.control.store.update("finished", state="paused", ended=time.time())
        self.control.store.beat("finished", True)
        self.control.store.request_stop("finished")
        self.assertEqual(self.control.store.latest()["state"], "paused")

    def test_immediate_stop(self):
        self.control.start({"mode": "demo"})
        self.until(lambda row: row["state"] == "running")
        self.control.stop(immediate=True)
        self.assertEqual(self.control.store.latest()["state"], "interrupted")

    def test_unsafe_parameters_and_missing_plan(self):
        for request in ({"mode": "demo", "workers": 3}, {"mode": "demo", "hours": 0},
                        {"mode": "codex", "plan": "../../secret"}):
            with self.assertRaises(ValueError):
                self.control.start(request)
        self.assertIsNone(self.control.store.latest())
        self.control.start({"mode": "demo", "calls": 0})
        self.assertNotIn("calls", self.control.store.latest()["config"])
        self.control.stop(immediate=True)


class EngineAdapterTest(unittest.TestCase):
    def test_real_engine_control_boundary_without_model_calls(self):
        from orchestrator.backend import Simulated
        with tempfile.TemporaryDirectory(prefix="galaxy2-adapter-test-") as directory:
            base = Path(directory)
            source = base / "source"
            source.mkdir()
            (source / "candidate.txt").write_text("wrong")
            (source / "reference.txt").write_text("right")
            check = {"kind": "exact", "candidate": "candidate.txt", "original": str(source / "reference.txt")}
            plan = {"version": 1, "milestone": {"id": "test", "acceptance": "Synthetic only"},
                    "tasks": [{"id": "test", "mac_need": "Test control adapter", "acceptance": "Exact synthetic text",
                               "editable": ["candidate.txt"], "inputs": [], "validators": [check], "native_checks": [check]}]}
            store = State(base / "cockpit")
            config = {"mode": "codex", "root": str(source), "engine_home": str(base / "engine"),
                      "plan_data": plan, "calls": 5, "workers": 1, "deadline": time.time() + 30}
            store.create("test", config)
            backend = Simulated({"test": [{"status": "candidate", "edits": [{"path": "candidate.txt", "content": "right"}]}]})
            with patch("orchestrator.backend.Codex", return_value=backend):
                state, result = run_engine(store, "test")
            self.assertEqual(state, "completed")
            self.assertEqual(result["integrated"], 1)
            # The corrected engine prepares a patch; it does not overwrite canonical files.
            self.assertEqual((source / "candidate.txt").read_text(), "wrong")
            self.assertEqual(result["backend"], "simulated")

    def test_stop_before_first_batch_and_explicit_resume(self):
        from orchestrator.backend import Simulated
        with tempfile.TemporaryDirectory(prefix="galaxy2-adapter-test-") as directory:
            base = Path(directory)
            source = base / "source"
            source.mkdir()
            (source / "x.txt").write_text("x")
            check = {"kind": "exact", "candidate": "x.txt", "original": str(source / "x.txt")}
            plan = {"version": 1, "milestone": {"id": "test", "acceptance": "Synthetic only"},
                    "tasks": [{"id": "test", "mac_need": "Control", "acceptance": "Exact text", "editable": ["x.txt"],
                               "inputs": [], "validators": [check], "native_checks": [check]}]}
            store = State(base / "cockpit")
            config = {"mode": "codex", "root": str(source), "engine_home": str(base / "engine"),
                      "plan_data": plan, "calls": 5, "workers": 1, "deadline": time.time() + 30}
            store.create("test", config)
            store.update("test", stop_requested=1)
            backend = Simulated({"test": [{"status": "candidate", "edits": []}]})
            with patch("orchestrator.backend.Codex", return_value=backend):
                state, result = run_engine(store, "test")
                self.assertEqual(state, "paused")
                self.assertEqual(result["tasks"][0]["state"], "pending")
                config["resume"] = store.session("test")["engine_run"]
                store.update("test", state="paused", ended=time.time())
                store.create("resume", config)
                state, result = run_engine(store, "resume")
            self.assertEqual(state, "completed")
            self.assertEqual(result["integrated"], 1)


if __name__ == "__main__":
    unittest.main()
