from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import json
import os
from pathlib import Path
import shutil
import threading
import time
import uuid

from .backend import MODELS
from .core import Refused, TransientBackendError, Store, command, digest, inside, lock, validate_plan, campaign_lock
from .tools import validate


class Engine:
    def __init__(self, root: Path, home: Path, plan: dict, backend, policy: dict | None = None):
        validate_plan(plan)
        self.root, self.home, self.plan, self.backend = root.resolve(), home.resolve(), plan, backend
        if self.home.is_relative_to(self.root):
            raise Refused('Runtime state must be outside the source tree (private data, no iCloud)')
        self.policy = {'max_workers': 4, 'max_model_calls': 4, 'max_run_calls': 50,
                       'coordinator': 'gpt-6.1-sol', 'reviewer': 'gpt-6.1-sol',
                       'tiers': MODELS, 'max_attempts': 4, 'max_task_calls': 8,
                       'max_task_tokens': 50000, 'max_blocked_attempts': 3,
                       'max_transient_retries': 3, 'transient_backoff_seconds': 2,
                       'stagnation_attempts': 2,
                       'timeout_seconds': 180, 'max_output_tokens': 4000,
                       'reasoning_effort': {'worker': 'medium', 'escalated_worker': 'high',
                                            'coordinator': 'medium', 'reviewer': 'high'}, **(policy or {})}
        if not 1 <= self.policy['max_workers'] <= 4 or not 1 <= self.policy['max_model_calls'] <= 4:
            raise Refused('Topology allows at most four workers and four concurrent model calls')
        if len(self.policy['tiers']) != 3:
            raise Refused('Exactly three escalation tiers are required')
        self.slots = threading.BoundedSemaphore(self.policy['max_model_calls'])
        self.calls_lock = threading.Lock()
        self.run_calls = 0

    def model(self, store, run, task, role, model, packet, workspace):
        with self.slots:
            retries = 0
            while True:
                with self.calls_lock:
                    if self.policy['max_run_calls'] is not None and self.run_calls >= self.policy['max_run_calls']:
                        raise Refused('Run call budget exhausted')
                    self.run_calls += 1
                row = next((r for r in store.rows(run) if r['id'] == task), None) if task else None
                if task:
                    count = store.db.execute("SELECT COUNT(*) FROM events WHERE run=? AND task=? AND kind='model_started'",
                                             (run, task)).fetchone()[0]
                    if ((self.policy['max_task_calls'] is not None and count >= self.policy['max_task_calls']) or
                        (self.policy['max_task_tokens'] is not None and row['spent'] >= self.policy['max_task_tokens'])):
                        raise Refused('Task model budget exhausted')
                    if (row['unknown'] and self.backend.name != 'simulated' and retries == 0
                            and self.policy['max_task_tokens'] is not None):
                        raise Refused('Previous token usage unknown; cannot guarantee the configured task token ceiling')
                store.event(run, task, 'model_started', {'role': role, 'model': model, 'retry': retries})
                try:
                    response = self.backend.call(role, model, packet, workspace, self.policy)
                    break
                except TransientBackendError as exc:
                    if task and self.backend.name != 'simulated':
                        store.update(run, task, unknown=row['unknown'] + 1)
                    store.event(run, task, 'model_failed', {'role': role, 'model': model,
                                'reason': str(exc)[-3000:], 'usage': None, 'transient': True})
                    if retries >= self.policy['max_transient_retries']:
                        raise
                    delay = self.policy['transient_backoff_seconds'] * (2 ** retries)
                    retries += 1
                    store.event(run, task, 'model_retry_scheduled', {'role': role, 'model': model,
                                'retry': retries, 'wait_seconds': delay, 'reason': str(exc)[-1000:]})
                    time.sleep(delay)
                except Exception as exc:
                    if task and self.backend.name != 'simulated':
                        store.update(run, task, unknown=row['unknown'] + 1)
                    store.event(run, task, 'model_failed', {'role': role, 'model': model,
                                'reason': str(exc)[-3000:], 'usage': None, 'transient': False})
                    raise
            usage = response.get('usage')
            known = isinstance(usage, dict) and all(isinstance(usage.get(k), int)
                                                   for k in ('input_tokens', 'output_tokens'))
            tokens = usage['input_tokens'] + usage['output_tokens'] if known else 0
            if task:
                store.update(run, task, spent=row['spent'] + tokens,
                             unknown=row['unknown'] + (not known and self.backend.name != 'simulated'))
            store.event(run, task, 'model_completed', {
                'role': role, 'model': model, 'usage': usage, 'seconds': response['seconds'],
                'simulation': response['simulation'], 'answer': response['answer'], 'runtime': response.get('runtime')})
            if task and self.policy['max_task_tokens'] is not None and row['spent'] + tokens > self.policy['max_task_tokens']:
                raise Refused('Token stop threshold crossed; result held for budget decision')
            return response['answer']

    def snapshot(self, task, workspace, run):
        workspace.mkdir(parents=True, exist_ok=False)
        baseline = {}
        files = set(task.get('inputs', []) + task['editable'])
        total = 0
        for name in sorted(files):
            source, target = inside(self.root, name), inside(workspace, name)
            baseline[name] = digest(source)
            overlay = inside(self.home / 'runs' / run / 'integration', name)
            if overlay.is_file():
                source = overlay
            if source.exists():
                if not source.is_file():
                    raise Refused('Snapshot inputs must be explicit files')
                total += source.stat().st_size
                if total > 64 * 1024 * 1024:
                    raise Refused('Snapshot exceeds 64 MiB; narrow the task')
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(source, target)
        return baseline

    def context(self, task, workspace, attempt, previous, store=None):
        files = {}
        total = 0
        private = set(task.get('private_inputs', []))
        for name in sorted(set(task.get('inputs', []) + task['editable'])):
            if name in private:
                continue
            path = inside(workspace, name)
            if path.is_file():
                text = path.read_text()
                total += len(text)
                if total > 120000:
                    raise Refused('Model context too broad; supply bounded reference extracts')
                files[name] = text
        lessons = store.verified_lessons(task.get('type_group', ''), 3) if store and task.get('type_group') else []
        return {'milestone': self.plan['milestone'], 'task': task, 'attempt': attempt,
                'current_code_and_reference': files, 'previous': previous,
                'verified_lessons': lessons,
                'instruction': 'Return only bounded edits. Facts, tested hypotheses, measured difference '
                               'and precise blocker are the escalation handoff; no raw transcript. '
                               'Verified lessons record prior failed checks followed by a candidate accepted '
                               'by deterministic validators and reviewer. Treat them as evidence to inspect, '
                               'not as universal rules or proof that the same fix applies.'}

    def edit(self, task, workspace, answer):
        seen = set()
        for edit in answer.get('edits', []):
            name = edit['path']
            if name not in task['editable'] or name in seen:
                raise Refused('Model edited an unauthorized or duplicate path')
            seen.add(name)
            if not isinstance(edit['content'], str) or len(edit['content']) > 256000:
                raise Refused('Invalid or oversized edit')
            target = inside(workspace, name)
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(edit['content'])

    def integrate(self, store, run, task, workspace, baseline):
        with lock(self.root / '.local/orchestrator-locks/integration.lock', wait=True):
            # The source checkpoint must still be the exact one reviewed, including input headers.
            for name, expected in baseline.items():
                if digest(inside(self.root, name)) != expected:
                    raise Refused(f'Concurrent source change: {name}; rebase and revalidate')
            reviewed_event = store.db.execute("SELECT data FROM events WHERE run=? AND task=? AND kind='accepted' ORDER BY seq DESC LIMIT 1", (run, task['id'])).fetchone()
            if not reviewed_event:
                raise Refused('Missing trusted review checkpoint')
            reviewed = json.loads(reviewed_event[0])['reviewed_hashes']
            proofs = validate(task['native_checks'], workspace)
            store.event(run, task['id'], 'native_checks', proofs)
            if not all(p['ok'] for p in proofs):
                raise Refused('Native integration validation failed')
            # Checks may be arbitrary trusted commands; recheck both roots after them.
            if any(digest(inside(workspace, n)) != h for n, h in reviewed.items()):
                raise Refused('Native check mutated reviewed sources')
            for name, expected in baseline.items():
                if digest(inside(self.root, name)) != expected:
                    raise Refused('Concurrent source change during native checks')
            changes = [n for n in task['editable'] if digest(inside(workspace, n)) != baseline[n]]
            journal = {'source_applied': False, 'integration_tree': str(self.home / 'runs' / run / 'integration'), 'files': {n: {'before': baseline[n], 'after': digest(inside(workspace, n))}
                                 for n in changes}, 'workspace': str(workspace)}
            store.update(run, task['id'], state='applying', detail=journal)
            # An interrupted apply is never automatically retried; status exposes the journal.
            for name in changes:
                target = inside(self.home / 'runs' / run / 'integration', name)
                target.parent.mkdir(parents=True, exist_ok=True)
                temporary = target.with_name(target.name+'.galaxy2-'+run+'.tmp')
                with temporary.open('xb') as f:
                    f.write(inside(workspace, name).read_bytes())
                    f.flush()
                    os.fsync(f.fileno())
                os.replace(temporary, target)
            # A patch is reviewable and never overwrites a concurrent external editor.
            import difflib
            patch = []
            for name in changes:
                original = inside(self.root, name)
                before = original.read_text().splitlines(keepends=True) if original.is_file() else []
                after = inside(workspace, name).read_text().splitlines(keepends=True)
                for line in difflib.unified_diff(before, after,
                        fromfile='a/'+name if original.is_file() else '/dev/null', tofile='b/'+name):
                    patch.append(line if line.endswith('\n') else line+'\n\\ No newline at end of file\n')
            patch_path = workspace / 'accepted.patch'
            patch_path.write_text(''.join(patch))
            if changes:
                patch_check = command(['git', '-c', 'core.fsmonitor=false', 'apply', '--check', str(patch_path)], self.root, 30)
                store.event(run, task['id'], 'patch_check', patch_check)
                if patch_check['returncode'] or patch_check['timeout']:
                    raise Refused('Generated patch does not apply to the unchanged source checkpoint')
            store.update(run, task['id'], state='integrated', detail=journal)
            store.event(run, task['id'], 'integrated', journal)

    def work(self, run, task):
        store = Store(self.home)
        key = task['id']
        try:
            row = next(r for r in store.rows(run) if r['id'] == key)
            workspace = self.home / 'runs' / run / key
            checkpoint = json.loads((self.home / 'runs' / run / 'source-checkpoint.json').read_text())
            if any(digest(inside(self.root, n)) != h for n, h in checkpoint['files'].items()):
                raise Refused('Source checkpoint changed; staged dependencies need revalidation')
            baseline = self.snapshot(task, workspace, run)
            immutable = {n: digest(inside(workspace, n)) for n in task.get('inputs', [])}
            tier = {'normal': 0, 'complex': 1, 'structural': 2}.get(task.get('complexity', 'normal'))
            if tier is None:
                raise Refused('Unknown complexity')
            previous, best, stagnant = {}, None, 0
            failed_checks = []
            repeated_failures = {}
            attempt = 0
            while self.policy['max_attempts'] is None or attempt < self.policy['max_attempts']:
                attempt += 1
                store.update(run, key, state='working', attempts=attempt, tier=tier)
                packet = self.context(task, workspace, attempt, previous, store)
                answer = self.model(store, run, key, 'worker', self.policy['tiers'][tier], packet, workspace)
                if answer.get('status') == 'blocked':
                    detail = {'reason': answer.get('blocker') or answer.get('summary') or 'Worker reported a blocker',
                              'facts': answer.get('facts', []), 'hypotheses': answer.get('hypotheses', [])}
                    previous.update(blocker=detail['reason'], facts=detail['facts'],
                                    hypotheses=detail['hypotheses'], diagnostics=[detail['reason']])
                    store.event(run, key, 'worker_blocked', detail)
                    blocked_limit = self.policy['max_blocked_attempts']
                    if blocked_limit is not None and attempt >= blocked_limit:
                        store.update(run, key, state='blocked', detail={**detail,
                                    'reason': 'Repair attempts exhausted: '+detail['reason']})
                        store.event(run, key, 'blocked', {'reason': 'Repair attempts exhausted', **detail})
                        return
                    previous_tier = tier
                    tier = min(tier + 1, 2)
                    store.event(run, key, 'repair_retry_scheduled', {
                        'attempt': attempt + 1, 'from': self.policy['tiers'][previous_tier],
                        'to': self.policy['tiers'][tier], 'handoff': previous})
                    continue
                proofs = []
                if answer['status'] == 'candidate':
                    self.edit(task, workspace, answer)
                    if any(digest(inside(workspace,n)) != h for n,h in immutable.items()):
                        raise Refused('Worker changed an immutable context, oracle or fixture')
                    before_checks = {n: digest(inside(workspace, n)) for n in baseline}
                    proofs = validate(task['validators'], workspace)
                    if any(digest(inside(workspace, n)) != h for n, h in before_checks.items()):
                        raise Refused('Automatic check mutated source or reference inputs')
                    store.event(run, key, 'automatic_checks', proofs)
                    if not all(p['ok'] for p in proofs):
                        failed_checks.extend([{k:v for k,v in p.items() if k in {
                            'kind','returncode','timeout','different_bytes','candidate_bytes','reference_bytes','stdout','stderr'}}
                            for p in proofs if not p['ok']])
                    if all(p['ok'] for p in proofs):
                        hashes = {n: digest(inside(workspace, n)) for n in baseline}
                        review_packet = {**self.context(task, workspace, attempt, previous, store),
                                         'candidate': answer, 'automatic_proofs': proofs}
                        verdict = self.model(store, run, key, 'reviewer', self.policy['reviewer'],
                                             review_packet, workspace)
                        if any(digest(inside(workspace, n)) != h for n, h in hashes.items()):
                            raise Refused('Reviewed sources changed')
                        if verdict['status'] == 'approve':
                            (workspace / '.reviewed.json').write_text(json.dumps(hashes))
                            store.update(run, key, state='accepted')
                            store.event(run, key, 'accepted', {'reviewed_hashes': hashes})
                            self.integrate(store, run, task, workspace, baseline)
                            store.save_verified_lesson(task.get('type_group', ''), run, key, {
                                'failed_checks': failed_checks[-6:],
                                'accepted_hashes': {n: digest(inside(workspace, n)) for n in task['editable']},
                                'evidence': 'failed deterministic checks followed by passing checks, reviewer approval, and private integration'
                            })
                            return
                        previous['review'] = verdict
                metrics = [p['different_bytes'] for p in proofs if 'different_bytes' in p]
                metric = sum(metrics) if metrics else None
                improved = metric is not None and (best is None or metric < best)
                stagnant = 0 if improved else stagnant + 1
                if improved:
                    best = metric
                previous.update(facts=answer.get('facts', []), hypotheses=answer.get('hypotheses', []),
                                blocker=answer.get('blocker', ''),
                                measured_difference=[{k: v for k, v in p.items() if k not in {'stdout','stderr'}}
                                                     for p in proofs],
                                diagnostics=[(p.get('stdout', '')+p.get('stderr', ''))[-5000:] for p in proofs])
                # Repeated identical evidence at the top tier must return to mission diagnosis.
                signature = json.dumps({'files': {n:digest(inside(workspace,n)) for n in task['editable']},
                                        'diagnostics':previous.get('diagnostics'), 'review':previous.get('review')},sort_keys=True)
                repeated_failures[signature] = repeated_failures.get(signature,0)+1
                if tier == 2 and repeated_failures[signature] >= 3:
                    store.update(run,key,state='blocked',detail={'reason':'Repeated identical top-tier failure; mission diagnosis required', **previous})
                    store.event(run,key,'stagnation_blocked',previous)
                    return
                # Compilation errors count as attempts; only persistent stagnation triggers escalation.
                if stagnant >= self.policy['stagnation_attempts'] and tier < 2:
                    tier += 1
                    stagnant = 0
                    store.event(run, key, 'escalated', {'to': self.policy['tiers'][tier], 'handoff': previous})
            store.update(run, key, state='blocked', detail={'reason': 'Attempt budget exhausted', **previous})
        except Exception as exc:
            if getattr(exc, 'safe_stop', False):
                store.update(run, key, state='pending', detail={'reason': str(exc)})
                store.event(run, key, 'paused', {'reason': str(exc), 'candidate_discarded': True})
                shutil.rmtree(workspace, ignore_errors=True)
                raise
            row = next(r for r in store.rows(run) if r['id'] == key)
            if row['state'] != 'applying':
                store.update(run, key, state='blocked', detail={'reason': str(exc)})
            store.event(run, key, 'blocked', {'reason': str(exc)})
        finally:
            store.close()

    def run(self, *, activate: bool = False, run_id: str | None = None, lease=None, on_created=None) -> str:
        if self.backend.name != 'simulated' and not activate:
            raise Refused('Campaign paused. An explicit future launch requires --activate-campaign')
        with campaign_lock(self.root, self.home, lease):
            store = Store(self.home)
            try:
                plan_json = json.dumps(self.plan, sort_keys=True)
                checkpoint_path = None
                if run_id:
                    prior = store.db.execute('SELECT * FROM runs WHERE id=?', (run_id,)).fetchone()
                    if not prior or prior['plan'] != plan_json or prior['backend'] != self.backend.name:
                        raise Refused('Resume requires identical plan and backend')
                    if any(r['state'] in {'working','accepted','applying'} for r in store.rows(run_id)):
                        raise Refused('Interrupted task/apply: inspect journal before creating a replacement run')
                else:
                    base_run = self.plan.get('base_run')
                    prior_overlay = None
                    if base_run:
                        prior = store.db.execute('SELECT state,backend FROM runs WHERE id=?', (base_run,)).fetchone()
                        prior_tasks = store.rows(base_run)
                        if not prior or prior['state'] != 'completed' or prior['backend'] != self.backend.name or not prior_tasks or any(t['state'] != 'integrated' for t in prior_tasks):
                            raise Refused('A staged base must be a completed run with every task integrated privately')
                        prior_overlay = self.home / 'runs' / base_run / 'integration'
                        prior_checkpoint = json.loads((self.home / 'runs' / base_run / 'source-checkpoint.json').read_text())
                        if any(digest(inside(self.root, n)) != h for n, h in prior_checkpoint['files'].items()):
                            raise Refused('Staged base source checkpoint is stale; review and rebase before continuing')
                    run_id = uuid.uuid4().hex[:12]
                    store.db.execute('INSERT INTO runs VALUES(?,?,?,?)',
                                     (run_id, plan_json, self.backend.name, 'running'))
                    store.db.executemany('INSERT INTO tasks(run,id,state) VALUES(?,?,?)',
                                         [(run_id,t['id'],'pending') for t in self.plan['tasks']])
                    store.db.commit()
                run_home = self.home / 'runs' / run_id
                run_home.mkdir(parents=True, exist_ok=True)
                checkpoint_path = run_home / 'source-checkpoint.json'
                if checkpoint_path.exists():
                    checkpoint = json.loads(checkpoint_path.read_text())
                    if any(digest(inside(self.root, n)) != h for n, h in checkpoint['files'].items()):
                        raise Refused('Source checkpoint changed; create a revised run and revalidate')
                else:
                    files = sorted({n for t in self.plan['tasks'] for n in t.get('inputs', [])+t['editable']})
                    checkpoint_path.write_text(json.dumps({'root':str(self.root),
                        'files':{n:digest(inside(self.root,n)) for n in files}}))
                    integration = run_home / 'integration'
                    integration.mkdir(exist_ok=True)
                    total = 0
                    for name in files:
                        source, target = inside(self.root, name), inside(integration, name)
                        if prior_overlay:
                            if inside(prior_overlay, name).is_file():
                                source = inside(prior_overlay, name)
                            elif not source.is_file() and name not in {p for t in self.plan['tasks'] for p in t['editable']}:
                                raise Refused(f'Staged base is missing required input: {name}')
                        if source.is_file():
                            total += source.stat().st_size
                            if total > 64 * 1024 * 1024:
                                raise Refused('Integration snapshot exceeds 64 MiB; narrow the plan')
                            target.parent.mkdir(parents=True, exist_ok=True)
                            shutil.copy2(source, target)
                self.run_calls = store.db.execute("SELECT COUNT(*) FROM events WHERE run=? AND kind='model_started'",
                                                  (run_id,)).fetchone()[0]
                if on_created:
                    on_created(run_id)
                while True:
                    rows = {r['id']: r for r in store.rows(run_id)}
                    eligible = [t for t in self.plan['tasks'] if rows[t['id']]['state'] == 'pending'
                                and all(rows[d]['state'] == 'integrated' for d in t.get('depends_on', []))]
                    if not eligible:
                        break
                    eligible.sort(key=lambda t: (-t.get('priority', 0), t.get('type_group', ''), t['id']))
                    coordinator = self.home / 'runs' / run_id / '_coordinator'
                    coordinator.mkdir(parents=True, exist_ok=True)
                    if self.policy['coordinator'] == 'deterministic':
                        answer = {'status':'plan','order':[t['id'] for t in eligible]}
                        store.event(run_id,None,'coordinator_ordered',{'mode':'dependency-priority','order':answer['order']})
                    else:
                        answer = self.model(store, run_id, None, 'coordinator', self.policy['coordinator'],
                                            {'milestone': self.plan['milestone'],
                                             'eligible': [t['id'] for t in eligible], 'tasks': eligible,
                                             'states': rows}, coordinator)
                    order = answer.get('order', [])
                    if answer['status'] != 'plan' or set(order) != {t['id'] for t in eligible} or len(order) != len(eligible):
                        raise Refused('Coordinator must return each eligible ID exactly once')
                    eligible.sort(key=lambda t: order.index(t['id']))
                    batch, groups, writes = [], set(), set()
                    for task in eligible:
                        group = task.get('type_group')
                        accesses = set(task['editable'] + task.get('inputs', []))
                        # Related type assumptions and overlapping read/write sets cannot race.
                        if group and group in groups or writes & accesses:
                            continue
                        if any(set(task['editable']) & set(t.get('inputs', []) + t['editable']) for t in batch):
                            continue
                        batch.append(task)
                        writes.update(task['editable'])
                        if group:
                            groups.add(group)
                        if len(batch) == self.policy['max_workers']:
                            break
                    store.event(run_id, None, 'batch', [t['id'] for t in batch])
                    with ThreadPoolExecutor(max_workers=self.policy['max_workers']) as pool:
                        for future in as_completed([pool.submit(self.work, run_id, t) for t in batch]):
                            future.result()
                state = 'completed' if all(r['state'] == 'integrated' for r in store.rows(run_id)) else 'blocked'
                store.db.execute('UPDATE runs SET state=? WHERE id=?', (state, run_id))
                store.db.commit()
                store.event(run_id, None, 'run_stopped', {'state': state,
                             'milestone_behavior_verified': False,
                             'note': 'Task acceptance is not full milestone/game validation'})
                return run_id
            except Exception:
                if run_id:
                    store.db.execute('UPDATE runs SET state=? WHERE id=?', ('blocked', run_id))
                    store.db.commit()
                raise
            finally:
                store.close()


def report(home: Path, run: str) -> dict:
    store = Store(home)
    try:
        row = store.db.execute('SELECT * FROM runs WHERE id=?', (run,)).fetchone()
        if not row:
            raise Refused('Unknown run')
        tasks = store.rows(run)
        calls = [json.loads(r[0]) for r in store.db.execute(
            "SELECT data FROM events WHERE run=? AND kind='model_completed'", (run,))]
        known = [c for c in calls if isinstance(c['usage'], dict) and all(isinstance(c['usage'].get(k), int) for k in ('input_tokens','output_tokens'))]
        started = store.db.execute("SELECT COUNT(*) FROM events WHERE run=? AND kind='model_started'", (run,)).fetchone()[0]
        integrated = sum(t['state'] == 'integrated' for t in tasks)
        accepted = store.db.execute("SELECT COUNT(DISTINCT task) FROM events WHERE run=? AND kind='accepted'", (run,)).fetchone()[0]
        input_tokens = sum(c['usage'].get('input_tokens', 0) for c in known)
        output_tokens = sum(c['usage'].get('output_tokens', 0) for c in known)
        checkpoint_file = home / 'runs' / run / 'source-checkpoint.json'
        checkpoint = json.loads(checkpoint_file.read_text()) if checkpoint_file.exists() else None
        current = all(digest(inside(Path(checkpoint['root']),n)) == h for n,h in checkpoint['files'].items()) if checkpoint else None
        return {'run': run, 'state': row['state'], 'source_applied': False,
                'source_checkpoint_current': current,
                'integration_tree': str(home / 'runs' / run / 'integration'), 'backend': row['backend'], 'tasks': tasks,
                'accepted': accepted, 'integrated': integrated, 'model_calls_completed': len(calls), 'model_calls_started': started,
                'model_calls_failed_or_incomplete': started-len(calls),
                'observed_input_tokens': input_tokens if known else None,
                'observed_output_tokens': output_tokens if known else None,
                'observed_cached_input_tokens': sum(c['usage'].get('cached_input_tokens',0) for c in known) if known else None,
                'calls_without_usage': started-len(known),
                'usage_complete': len(known) == started,
                'observed_tokens_per_integrated_result': (input_tokens+output_tokens)/integrated
                    if integrated and len(known) == started else None,
                'observed_tokens_per_accepted_result': (input_tokens+output_tokens)/accepted
                    if accepted and len(known) == started else None,
                'cost_eur': None, 'subscription_quota_percent': None,
                'milestone_behavior_verified': False}
    finally:
        store.close()
