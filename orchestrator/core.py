from __future__ import annotations

import contextlib
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import signal
import sqlite3
import subprocess
import time
from typing import Any


class Refused(RuntimeError):
    pass


class TransientBackendError(Refused):
    """A provider/network failure that is safe to retry a small number of times."""
    pass


def digest(path: Path) -> str | None:
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else None


def relative(value: str) -> Path:
    p = Path(value)
    if not value or p.is_absolute() or '..' in p.parts or p == Path('.'):
        raise Refused(f'Expected a relative file path: {value}')
    if any(part in {'.git', '.env', 'orig', '__pycache__'} for part in p.parts):
        raise Refused(f'Forbidden path: {value}')
    if p.suffix.lower() in {'.dol', '.iso', '.rvz', '.wbfs', '.gpr'}:
        raise Refused(f'Private binary is not a source input: {value}')
    return p


def inside(base: Path, value: str) -> Path:
    p = base / relative(value)
    # Resolving a missing path also resolves its parents; symlinks never escape the workspace.
    if not p.resolve().is_relative_to(base.resolve()):
        raise Refused(f'Path escapes workspace: {value}')
    if p.is_symlink():
        raise Refused(f'Symlink is not editable: {value}')
    return p


@contextlib.contextmanager
def lock(path: Path, shared: bool = False, wait: bool = False):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('a') as stream:
        try:
            fcntl.flock(stream, (fcntl.LOCK_SH if shared else fcntl.LOCK_EX) | (0 if wait else fcntl.LOCK_NB))
        except BlockingIOError as exc:
            raise Refused(f'Resource busy: {path.name}') from exc
        try:
            yield
        finally:
            fcntl.flock(stream, fcntl.LOCK_UN)


def clean_env() -> dict[str, str]:
    # Do not pass inherited account/API overrides or secrets to tools/model children.
    allowed = {'PATH', 'HOME', 'USER', 'TMPDIR', 'LANG', 'LC_ALL', 'SDKROOT',
               'JAVA_HOME', 'DEVELOPER_DIR', 'SYSTEMROOT', 'CODEX_HOME'}
    return {k: v for k, v in os.environ.items() if k in allowed}


def command(argv: list[str], cwd: Path, timeout: int = 120,
            stdin: str | None = None, sandbox: bool = False) -> dict[str, Any]:
    start = time.monotonic()
    env = clean_env()
    if sandbox:
        if not Path('/usr/bin/sandbox-exec').is_file():
            raise Refused('macOS deterministic-tool sandbox unavailable; refusing unsandboxed candidate execution')
        scratch = cwd / '.tmp'
        scratch.mkdir(exist_ok=True)
        env['TMPDIR'] = str(scratch)
        profile = ('(version 1)(allow default)(deny network*)(deny file-write*)'
                   '(allow file-write* (subpath '+json.dumps(str(cwd.resolve()))+'))'
                   '(allow file-write* (literal "/dev/null"))')
        argv = ['/usr/bin/sandbox-exec', '-p', profile, *argv]
    proc = subprocess.Popen(argv, cwd=cwd, env=env, text=True,
                            stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE, start_new_session=True)
    timed_out = False
    try:
        stdout, stderr = proc.communicate(stdin, timeout=timeout)
    except (subprocess.TimeoutExpired, KeyboardInterrupt):
        timed_out = True
        os.killpg(proc.pid, signal.SIGTERM)
        try:
            stdout, stderr = proc.communicate(timeout=2)
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            stdout, stderr = proc.communicate()
    return {'returncode': proc.returncode, 'stdout': stdout, 'stderr': stderr,
            'timeout': timed_out, 'seconds': round(time.monotonic() - start, 3)}


class Store:
    """One connection per thread. SQLite + process lock make resumes explicit."""
    def __init__(self, home: Path):
        self.home = home
        home.mkdir(parents=True, exist_ok=True)
        self.db = sqlite3.connect(home / 'state.sqlite', timeout=30)
        self.db.row_factory = sqlite3.Row
        self.db.executescript('''
          PRAGMA journal_mode=WAL;
          CREATE TABLE IF NOT EXISTS runs(id TEXT PRIMARY KEY, plan TEXT, backend TEXT, state TEXT);
          CREATE TABLE IF NOT EXISTS tasks(run TEXT,id TEXT,state TEXT,attempts INTEGER DEFAULT 0,
            tier INTEGER DEFAULT 0,spent INTEGER DEFAULT 0,unknown INTEGER DEFAULT 0,
            detail TEXT DEFAULT '{}',PRIMARY KEY(run,id));
          CREATE TABLE IF NOT EXISTS events(seq INTEGER PRIMARY KEY,run TEXT,task TEXT,
            kind TEXT,data TEXT,at REAL);
          CREATE TABLE IF NOT EXISTS lessons(id INTEGER PRIMARY KEY,tag TEXT NOT NULL,
            source_run TEXT NOT NULL,source_task TEXT NOT NULL,payload TEXT NOT NULL,verified_at REAL NOT NULL);
          CREATE INDEX IF NOT EXISTS lessons_by_tag ON lessons(tag,verified_at DESC);
        ''')
        self.db.commit()

    def event(self, run: str, task: str | None, kind: str, data: Any):
        self.db.execute('INSERT INTO events(run,task,kind,data,at) VALUES(?,?,?,?,?)',
                        (run, task, kind, json.dumps(data), time.time()))
        self.db.commit()

    def update(self, run: str, task: str, **values):
        if not set(values) <= {'state', 'attempts', 'tier', 'spent', 'unknown', 'detail'}:
            raise Refused('Invalid task state field')
        values = {k: json.dumps(v) if k == 'detail' else v for k, v in values.items()}
        self.db.execute('UPDATE tasks SET '+','.join(k+'=?' for k in values)+' WHERE run=? AND id=?',
                        (*values.values(), run, task))
        self.db.commit()

    def rows(self, run: str) -> list[dict]:
        return [dict(r) for r in self.db.execute('SELECT * FROM tasks WHERE run=? ORDER BY id', (run,))]

    def save_verified_lesson(self, tag: str, run: str, task: str, payload: dict):
        if not tag or not payload.get('failed_checks') or not payload.get('accepted_hashes'):
            return
        self.db.execute('INSERT INTO lessons(tag,source_run,source_task,payload,verified_at) VALUES(?,?,?,?,?)',
                        (tag, run, task, json.dumps(payload), time.time()))
        self.db.commit()

    def verified_lessons(self, tag: str, limit: int = 3) -> list[dict]:
        rows = self.db.execute('SELECT source_run,source_task,payload FROM lessons WHERE tag=? '
                               'ORDER BY verified_at DESC LIMIT ?', (tag, limit)).fetchall()
        return [{'source_run': r[0], 'source_task': r[1], **json.loads(r[2])} for r in rows]

    def close(self):
        self.db.close()


def validate_plan(plan: dict):
    if plan.get('version') != 1 or not plan.get('milestone', {}).get('acceptance'):
        raise Refused('Plan needs version 1 and explicit milestone acceptance')
    if 'base_run' in plan and not re.fullmatch(r'[0-9a-f]{12}', str(plan['base_run'])):
        raise Refused('base_run must name a completed 12-character private run')
    tasks = plan.get('tasks', [])
    ids = [t['id'] for t in tasks]
    if len(set(ids)) != len(ids) or not ids:
        raise Refused('Task IDs must be unique and nonempty')
    for task in tasks:
        if not re.fullmatch(r'[a-z0-9][a-z0-9_-]{0,79}', task['id']):
            raise Refused('Unsafe task ID')
        if not task.get('mac_need') or not task.get('acceptance') or not task.get('editable'):
            raise Refused('Each task needs mac_need, acceptance and bounded editable files')
        if task.get('agent_role', 'reconstruction') not in {'reconstruction', 'rust-porting'}:
            raise Refused('Unknown worker specialization')
        if not set(task.get('depends_on', [])) <= set(ids):
            raise Refused('Unknown dependency')
        if set(task.get('inputs', [])) & set(task['editable']):
            raise Refused('Inputs/oracles are immutable and must be disjoint from editable files')
        if not set(task.get('private_inputs', [])) <= set(task.get('inputs', [])):
            raise Refused('Private inputs must also be declared immutable inputs')
        for p in task.get('inputs', []) + task['editable']:
            relative(p)
        if not task.get('validators') or not task.get('native_checks'):
            raise Refused('Require automatic validators and native integration checks')
        for checks in (task['validators'], task['native_checks']):
            if not any(spec.get('kind') in {'exact', 'behavior'} for spec in checks):
                raise Refused('Require exact or behavioral proof; compilation alone is insufficient')
        for spec in task['validators'] + task['native_checks']:
            if spec.get('kind') == 'behavior':
                for arg in spec.get('argv', []):
                    if re.fullmatch(r'[^\s]+\.(py|sh)', arg) and arg not in task.get('inputs', []):
                        raise Refused('Behavior test scripts must be declared as immutable inputs')
            if spec.get('kind') not in {'command', 'exact', 'objdiff', 'wii', 'native', 'behavior'}:
                raise Refused('Unknown deterministic tool kind')
    visiting, done = set(), set()
    def visit(key):
        if key in visiting:
            raise Refused('Dependency cycle')
        if key in done:
            return
        visiting.add(key)
        for dep in tasks[ids.index(key)].get('depends_on', []):
            visit(dep)
        visiting.remove(key)
        done.add(key)
    for key in ids:
        visit(key)


class CampaignLease:
    def __init__(self, home):
        self.home, self.active = home.resolve(), True


@contextlib.contextmanager
def campaign_lock(root: Path, home: Path, lease=None):
    """One campaign/mission across source snapshots, plus the legacy root lock."""
    if lease is not None:
        if not isinstance(lease, CampaignLease) or not lease.active or lease.home != home.resolve():
            raise Refused('Invalid campaign lease')
        yield lease
        return
    with lock(home / 'locks/campaign.lock'), lock(root / '.local/orchestrator-locks/campaign.lock'):
        owned = CampaignLease(home)
        try:
            yield owned
        finally:
            owned.active = False
