"""Persistent mission controller above bounded Engine campaigns. Private roots only."""
from __future__ import annotations
import json
import os
from pathlib import Path
import shutil
import time
import uuid

from .core import Refused, TransientBackendError, Store, campaign_lock, command, digest, inside, validate_plan
from .engine import Engine, report
from .tools import validate


def atomic_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_suffix('.tmp')
    with temp.open('w') as stream:
        json.dump(value, stream, ensure_ascii=False, indent=2)
        stream.flush()
        os.fsync(stream.fileno())
    os.replace(temp, path)


def source_copy(source, target):
    target.mkdir(parents=True, exist_ok=False)
    for directory in ('native', 'orchestration', 'platform', 'docs'):
        base = source / directory
        if not base.is_dir():
            continue
        for path in base.rglob('*'):
            if (not path.is_file() or path.is_symlink() or
                any(p in {'.build', '__pycache__', '.git', '.tmp'} for p in path.parts) or
                path.suffix not in {'.rs','.py','.cpp','.c','.h','.hpp','.md','.json','.txt','.mm','.metal'}):
                continue
            if path.stat().st_size > 2*1024*1024:
                continue
            dest = target / path.relative_to(source)
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(path, dest)


    # Public reference files requested outside native/ are copied explicitly, never clones.
    extra=source/'mission-inputs.json'
    if extra.is_file():
        entries=json.loads(extra.read_text())
        for name,expected in entries.items():
            path=inside(source,name)
            if digest(path)!=expected:
                raise Refused('Frozen mission reference changed: '+name)
            dest=inside(target,name);dest.parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(path,dest)
        atomic_json(target/'mission-inputs.json',entries)


def overlay_accepted(home, run, destination, *, canonical=None):
    """Rebase ONLY reviewed edits, never old validators/checkpoints. Refuse conflicts."""
    store = Store(home)
    try:
        row = store.db.execute('SELECT plan FROM runs WHERE id=?', (run,)).fetchone()
        if not row:
            raise Refused('Unknown source run '+run)
        plan = json.loads(row[0])
        tasks = {t['id']:t for t in plan['tasks']}
        receipt = []
        for task in store.rows(run):
            if task['state'] != 'integrated':
                continue
            detail = json.loads(task['detail'])
            reviewed = store.db.execute("SELECT data FROM events WHERE run=? AND task=? AND kind='accepted' ORDER BY seq DESC LIMIT 1", (run,task['id'])).fetchone()
            if not reviewed:
                raise Refused('Missing review for '+task['id'])
            hashes = json.loads(reviewed[0])['reviewed_hashes']
            for name, values in detail['files'].items():
                if name not in tasks[task['id']]['editable']:
                    raise Refused('Journal contains noneditable file')
                src = inside(home/'runs'/run/'integration', name)
                if digest(src) != values['after'] or hashes.get(name) != values['after']:
                    raise Refused('Private accepted edit has changed: '+name)
                # The rebase may refresh trusted inputs, but must not erase new canonical code.
                current = digest(inside(canonical or destination, name))
                if current not in {values['before'],values['after']}:
                    raise Refused('Rebase conflict requires reconciliation: '+name)
                dest = inside(destination, name)
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(src, dest)
                receipt.append({'path':name, 'from_run':run, 'sha256':values['after']})
        return plan, receipt
    finally:
        store.close()


class Supervisor:
    def __init__(self, root, home, backend, policy, mission='native-mac'):
        self.root, self.home = root.resolve(), home.resolve()
        if self.home.is_relative_to(self.root):
            raise Refused('Mission state must be outside sources')
        self.backend, self.policy = backend, policy
        if mission != Path(mission).name or not mission.replace('-','').isalnum():
            raise Refused('Unsafe mission ID')
        self.directory = self.home/'missions'/mission
        self.directory.mkdir(parents=True, exist_ok=True)
        self.path = self.directory/'state.json'
        self.state = json.loads(self.path.read_text()) if self.path.exists() else {
            'mission':mission, 'stage':'bootstrap', 'cycle':0, 'regressions':[],
            'source_applied':False, 'status':'ready', 'history':[], 'requests':[]}
        self.lease = None

    def event(self, kind, **data):
        value = {'at':time.time(),'kind':kind, **data}
        with (self.directory/'events.jsonl').open('a') as stream:
            stream.write(json.dumps(value, ensure_ascii=False)+'\n')
            stream.flush()
            os.fsync(stream.fileno())
        self.state.update(updated_at=value['at'], last_event=value, pid=os.getpid())
        atomic_json(self.path, self.state)
        print(json.dumps(value, ensure_ascii=False), flush=True)

    def bootstrap(self):
        # Each retry gets a new private tree. No old source-checkpoint is rewritten.
        target = self.directory/('rebased-'+uuid.uuid4().hex[:10])
        source_copy(self.root, target)
        receipts, regressions = [], []
        for run in ('73b1eb2ede3f','10b85bf82d16'):
            plan, edits = overlay_accepted(self.home, run, target, canonical=self.root)
            receipts += edits
            regressions += plan['tasks']
        self.event('rebase_started', root=str(target), edits=len(receipts))
        proofs = self.regress(target, regressions)
        atomic_json(target/'rebase-receipt.json', {
            'edits':receipts, 'proofs':proofs,
            'fresh_oracles':{n:digest(inside(target,n)) for t in regressions for n in t['inputs'] if '/checks/' in n},
            'source_applied':False})
        self.state.update(current_root=str(target), regressions=regressions, stage='prepare_initial')
        self.event('rebase_verified', checks=len(proofs), root=str(target))

    def regress(self, root, tasks):
        protected = {str(p.relative_to(root)):digest(p) for p in root.rglob('*') if p.is_file()
                     and not any(x in {'.build','__pycache__','.tmp'} or x in {'_planner','_oracle-review','_initial-review'} for x in p.relative_to(root).parts)
                     and p.suffix in {'.rs','.py','.cpp','.c','.h','.hpp','.md','.json','.txt'}}
        proofs = []
        seen = set()
        for task in tasks:
            for spec in task['validators']+task['native_checks']:
                key = json.dumps(spec, sort_keys=True)
                if key in seen:
                    continue
                seen.add(key)
                result = validate([spec], root)[0]
                if any(digest(inside(root,n))!=h for n,h in protected.items()):
                    raise Refused('Regression command mutated protected code/oracles')
                proofs.append({'task':task['id'], **result})
                if not result['ok']:
                    self.event('regression_failed', task=task['id'], proof=result)
                    raise Refused('Immutable regression gate failed: '+task['id'])
        return proofs

    def initial(self):
        plan = json.loads((self.root/'orchestration/plans/geometry-positions-v1.json').read_text())
        target = self.new_root()
        oracle='native/rust/geometry/checks/validate.py'
        result=command([str(self.root/'.venv/bin/python'),'-S',oracle,'--mode','self-test'],target,120,sandbox=True)
        if result['returncode'] or result['timeout']:
            raise Refused('Initial independent oracle self-test failed: '+result['stderr'])
        controls=[]
        spec=plan['tasks'][0]['validators'][0]
        for mutant in ('reject-all','zero','unscaled','zero-small'):
            check={**spec,'argv':spec['argv']+['--mutant',mutant]}
            proof=validate([check],target)[0]
            if proof['ok'] or proof.get('timeout'):
                raise Refused('Oracle failed to reject behavioral mutant '+mutant)
            controls.append({'mutant':mutant,'rejected':True,'diagnostic':proof['stderr'][-1000:]})
        metadata_spec=plan['tasks'][0]['native_checks'][0]
        metadata_spec={**metadata_spec,'argv':['metadata' if x=='native' else x for x in metadata_spec['argv']]}
        metadata=validate([metadata_spec],target)[0]
        if not metadata['ok']:
            raise Refused('Independent private corpus metadata inspection failed: '+metadata['stderr'])
        review_packet={
            'instruction':'Independently audit the initial position-decoder contract and oracle against the frozen primary references. Reject false positive/negative fixtures, wrong endian/type/layout assumptions, ungrounded claims or weak behavioral tests. Worker source is a pending stub. Approve only the task contract and independent oracle, not a port result.',
            'plan':plan,'self_test':result,'mutation_controls':controls,'independent_private_corpus_metadata':json.loads(metadata['stdout']),
            'files':{n:inside(target,n).read_text() for n in plan['tasks'][0]['inputs'] if n not in plan['tasks'][0]['private_inputs']}}
        review=self.model('reviewer',review_packet,target/'_initial-review')
        if review['status']!='approve':
            raise Refused('Initial oracle review rejected: '+review.get('summary',''))
        self.event('initial_oracle_verified',self_test=result['stdout'],mutation_controls=controls)
        self.accept_plan(target, plan, trusted=True)

    def new_root(self):
        target = self.directory/f"cycle-{self.state['cycle']+1:04d}-{uuid.uuid4().hex[:6]}"
        source_copy(Path(self.state['current_root']), target)
        return target

    def model(self, role, packet, workspace):
        workspace.mkdir(parents=True, exist_ok=True)
        model = self.policy.get('mission_planner' if role=='mission_planner' else 'mission_reviewer', 'gpt-6-astra' if role == 'mission_planner' and self.state.get('repair_count',0) else 'gpt-6.1-sol')
        self.event('mission_model_started', role=role, model=model)
        result = self.backend.call(role, model, packet, workspace,
            {**self.policy, 'max_output_tokens':16000 if role=='mission_planner' else 4000, 'timeout_seconds':600})
        self.event('mission_model_completed', role=role, model=model, usage=result.get('usage'), answer=result['answer'])
        return result['answer']

    def context(self):
        root = Path(self.state['current_root'])
        catalogue = sorted(str(p.relative_to(root)) for base in ('native','orchestration','platform')
                           for p in (root/base).rglob('*') if p.is_file() and
                           '.build' not in p.parts and '__pycache__' not in p.parts and p.suffix in {'.rs','.py','.hpp','.cpp','.md','.json','.txt'})
        selected = ['docs/portage-mac.md','orchestration/next-milestone.proposal.json',
                    'native/rust/geometry/CONTRACT.md','native/rust/geometry/checks/validate.py',
                    'native/rust/geometry/src/positions.rs']
        selected += [n for t in self.state.get('plan',{}).get('tasks',[]) for n in t.get('inputs',[])+t['editable'] if n not in t.get('private_inputs',[])]
        selected += self.state.get('requests', [])
        files = {}
        for name in dict.fromkeys(selected):
            path = inside(root, name)
            if not path.is_file():
                path = inside(self.root, name)
            if path.is_file() and path.stat().st_size <= 70000:
                files[name] = path.read_text()
        if sum(len(s) for s in files.values()) > 200000:
            raise Refused('Planner context too broad; narrow source requests')
        return {'goal':'Faithful native Galaxy 2 on Mac Apple Silicon; next geometry then private Aurora/Metal model, then fidelity milestones. No mission stop at queue exhaustion.',
                'source_applied':False, 'catalogue':catalogue, 'sources':files,
                'primary_reference_paths':['vendor/garigari/libs/JSystem/include/JSystem/J3DGraphLoader/J3DShapeFactory.hpp','vendor/garigari/libs/JSystem/include/JSystem/J3DGraphLoader/J3DModelLoader.hpp','vendor/garigari/src/JSystem/J3DGraphLoader/J3DShapeFactory.cpp','vendor/garigari/libs/RVL_SDK/include/revolution/gx/GXEnum.h','vendor/aurora/examples/simple.c','native/CMakeLists.txt','native/tools/reuse_aurora.py'],
                'history':self.state['history'][-8:], 'diagnostic':self.state.get('diagnostic'),
                'previous_proposal_feedback':self.state.get('feedback'),
                'tools':json.loads((root/'orchestration/toolchain.json').read_text()),
                'python':str(self.root/'.venv/bin/python'), 'canonical_root_readonly':str(self.root),
                'instructions':'Use READ:path in facts to request local references (vendor is read only). No copyrighted binary contents are sent. New validators must be independent, calibrated and reviewed; existing regressions remain mandatory. Return exact external blocker if evidence genuinely unavailable; do not invent progress.'}

    def prepare(self):
        packet = self.context()
        target = self.new_root()
        answer = self.model('mission_planner', packet, target/'_planner')
        reads = [f[5:] for f in answer.get('facts',[]) if f.startswith('READ:')]
        if reads:
            for name in reads:
                path = inside(self.root, name)
                if not path.is_file() or path.suffix not in {'.rs','.py','.cpp','.c','.h','.hpp','.md','.json','.txt'}:
                    raise Refused('Invalid source request '+name)
            previous = set(self.state['requests'])
            self.state['requests'] = list(dict.fromkeys(self.state['requests']+reads))
            if set(reads) <= previous:
                raise Refused('Repeated source request without new evidence')
            self.event('references_requested', paths=reads)
            return
        if answer['status'] == 'blocked':
            raise Refused('Planner evidence blocker: '+answer.get('blocker',''))
        edits = answer.get('edits', [])
        plan_edits = [e for e in edits if e['path']=='mission-plan.json']
        if answer['status'] != 'plan' or len(plan_edits)!=1:
            raise Refused('Planner must submit exactly one mission-plan.json')
        plan = json.loads(plan_edits[0]['content'])
        for edit in edits:
            name = edit['path']
            if name == 'mission-plan.json':
                continue
            if not name.startswith(('native/','orchestration/mission/')):
                raise Refused('Planner file outside private milestone scope')
            path = inside(target, name)
            if path.exists():
                raise Refused('Planner cannot replace existing source/oracle: '+name)
            if len(edit['content']) > 256000:
                raise Refused('Oversized planner edit')
            path.parent.mkdir(parents=True,exist_ok=True)
            path.write_text(edit['content'])
        review = self.model('reviewer', {
            'role':'Independent mission oracle review. Reject weak/tautological tests, incorrect format assumptions, ungrounded tasks, shell/network/external writes, missing positive/negative controls. Never approve based on compilation alone. Check provenance against primary sources. Candidate files may be new stubs; workers implement after review. Existing gates cannot change.',
            'proposal':answer, 'plan':plan, 'context':packet}, target/'_oracle-review')
        if review['status'] != 'approve':
            raise Refused('Independent oracle review rejected: '+review.get('summary',''))
        self.accept_plan(target, plan)

    def accept_plan(self, target, plan, trusted=False):
        validate_plan(plan)
        if 'base_run' in plan:
            raise Refused('Mission uses newly rebased source roots, no stale base_run')
        all_tasks=self.state['regressions']+plan['tasks']
        frozen={n for t in self.state['regressions'] for n in t.get('inputs',[])}-{n for t in self.state['regressions'] for n in t['editable']}
        oracle_scripts={arg for t in all_tasks for spec in t['validators']+t['native_checks'] for arg in spec.get('argv',[]) if arg.endswith(('.py','.sh')) and not Path(arg).is_absolute()}
        frozen |= oracle_scripts
        if any(set(t['editable']) & frozen for t in plan['tasks']):
            raise Refused('Plan attempts to edit a frozen oracle/reference, including across tasks')
        for task in plan['tasks']:
            if any(not n.startswith(('native/','orchestration/mission/')) for n in task['editable']):
                raise Refused('Task edit outside private code scope')
            if not task.get('provenance'):
                raise Refused('Task missing primary reference provenance')
            if any('/checks/' in n or n.endswith('CONTRACT.md') for n in task['editable']):
                raise Refused('Worker may not edit an oracle/contract')
        extra_path=target/'mission-inputs.json'
        extras=json.loads(extra_path.read_text()) if extra_path.is_file() else {}
        for task in plan['tasks']:
            for name in task.get('inputs',[]):
                dest=inside(target,name)
                if dest.is_file():
                    continue
                source=inside(self.root,name)
                if (not source.is_file() or source.is_symlink() or source.stat().st_size>200000
                    or source.suffix not in {'.rs','.py','.cpp','.c','.h','.hpp','.md','.json','.txt','.mm','.metal'}):
                    raise Refused('Required immutable source reference unavailable: '+name)
                dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,dest)
                extras[name]=digest(dest)
        if extras:
            atomic_json(extra_path,extras)
        if not trusted:
            if not plan.get('oracle_checks'):
                raise Refused('Missing independent oracle self checks')
            checks = self.regress(target,[{'id':'oracle-self-test','validators':plan['oracle_checks'],'native_checks':[]}])
            if not all(p['ok'] for p in checks):
                raise Refused('Oracle self checks failed: '+json.dumps(checks)[-8000:])
            self.calibrate(target, plan)
        atomic_json(target/'mission-plan.json', plan)
        self.state.update(plan=plan, campaign_root=str(target), stage='campaign', active_run=None,
                          cycle=self.state['cycle']+1, repair_count=0, feedback=None)
        self.event('milestone_prepared', milestone=plan['milestone'], root=str(target))

    def calibrate(self, target, plan):
        cases = plan.get('calibration_cases', [])
        tasks = {t['id']:t for t in plan['tasks']}
        for key in tasks:
            if {c['expect_pass'] for c in cases if c['task']==key} != {True,False}:
                raise Refused('Missing calibrated positive/negative candidate for '+key)
        for i, case in enumerate(cases):
            task = tasks[case['task']]
            testroot = self.directory/('calibration-'+uuid.uuid4().hex[:10])
            source_copy(target,testroot)
            for edit in case['edits']:
                if edit['path'] not in task['editable']:
                    raise Refused('Calibration edited oracle/input')
                path = inside(testroot,edit['path']);path.parent.mkdir(parents=True,exist_ok=True)
                path.write_text(edit['content'])
            passed = all(p['ok'] for p in validate(task['validators']+task['native_checks'],testroot))
            if passed != case['expect_pass']:
                raise Refused('Oracle calibration did not distinguish case '+str(i))
        self.event('oracles_calibrated', cases=len(cases))

    def campaign(self):
        plan, root = self.state['plan'], Path(self.state['campaign_root'])
        # Never resume interrupted working/applying journals blindly.
        if self.state.get('active_run'):
            run = self.state['active_run']
            result = report(self.home,run)
            if result['state']=='completed':
                self.state.update(stage='verify')
                return
            self.state.update(diagnostic=result,stage='diagnose')
            return
        def created(run):
            self.state['active_run']=run
            self.event('campaign_started', run=run, milestone=plan['milestone']['id'])
        engine = Engine(root,self.home,plan,self.backend,self.policy)
        run = engine.run(activate=True,lease=self.lease,on_created=created)
        result = report(self.home,run)
        self.state['diagnostic'] = result if result['state']!='completed' else None
        self.state['stage'] = 'verify' if result['state']=='completed' else 'diagnose'
        self.event('campaign_returned', run=run,state=result['state'])

    def verify(self):
        run, plan = self.state['active_run'], self.state['plan']
        # Newly prepared contracts/oracles are needed, not only the previous baseline.
        # so start from the actual campaign source, which remains frozen afterwards.
        target2 = self.directory/('verified-'+uuid.uuid4().hex[:10])
        source_copy(Path(self.state['campaign_root']),target2)
        overlay_accepted(self.home,run,target2)
        tasks = self.state['regressions'] + plan['tasks']
        try:
            proofs = self.regress(target2,tasks)
        except Refused as exc:
            self.state.update(stage='diagnose',diagnostic={'regression':str(exc)},campaign_root=str(target2))
            self.event('milestone_regression_needs_correction',run=run,reason=str(exc))
            return
        atomic_json(target2/'verification.json',{'run':run,'proofs':proofs,'source_applied':False})
        self.state['history'].append({'run':run,'milestone':plan['milestone'],
            'verified_checks':len(proofs),'scope':'Task contract only; no visual/gameplay claim'})
        self.state.update(current_root=str(target2),regressions=tasks,stage='prepare',active_run=None,
                          diagnostic=None, repair_count=0, requests=[])
        self.event('milestone_verified_next_requested',run=run,checks=len(proofs))

    def diagnose(self):
        diagnostic = self.state.get('diagnostic')
        self.event('diagnosis_started', run=self.state.get('active_run'))
        plan = self.state['plan']
        root = Path(self.state['campaign_root'])
        diagnosis_root=self.directory/('diagnostic-source-'+uuid.uuid4().hex[:10])
        source_copy(root,diagnosis_root)
        if self.state.get('active_run'):
            overlay_accepted(self.home,self.state['active_run'],diagnosis_root)
        # Include actual failed candidates, not only their original pending stubs.
        for task in plan['tasks']:
            for name in task['editable']:
                prior=inside(self.home/'runs'/str(self.state.get('active_run'))/task['id'],name)
                if prior.is_file():
                    dest=inside(diagnosis_root,name);dest.parent.mkdir(parents=True,exist_ok=True)
                    shutil.copy2(prior,dest)
        root=diagnosis_root
        answer = self.model('reviewer', {
            'instruction':'Diagnose the failed campaign. Return approve only for a concrete recoverable correction to worker task evidence/contract (never weaken tests); use edits ONLY to existing task editable files with complete repaired source, then unchanged checks are run. For missing primary evidence return READ:path in facts. For external blocker return blocked with exact reason. Do not simply retry the identical failing task.',
            'diagnostic':diagnostic,'context':self.context(),'plan':plan,
            'current_sources':{n:inside(root,n).read_text() for t in plan['tasks'] for n in t['editable'] if inside(root,n).is_file()}},self.directory/('diagnosis-'+uuid.uuid4().hex[:8]))
        reads=[f[5:] for f in answer.get('facts',[]) if f.startswith('READ:')]
        if reads:
            self.state['requests']=list(dict.fromkeys(self.state['requests']+reads))
            self.state.update(stage='prepare',feedback=answer,active_run=None)
            self.event('diagnosis_requests_replan',paths=reads)
            return
        if not answer.get('edits'):
            raise Refused('Diagnosis needs new evidence or a concrete correction: '+answer.get('blocker',answer.get('summary','')))
        target=self.directory/('repair-'+uuid.uuid4().hex[:10]);source_copy(root,target)
        editable={n for t in plan['tasks'] for n in t['editable']}
        for edit in answer['edits']:
            if edit['path'] not in editable:
                raise Refused('Repair may not alter oracles')
            output=inside(target,edit['path']);output.parent.mkdir(parents=True,exist_ok=True)
            output.write_text(edit['content'])
        # Execute the proposed correction against exactly the existing gates before relaunch.
        proofs=self.regress(target,plan['tasks'])
        self.event('correction_tested',checks=len(proofs), root=str(target))
        self.state.update(campaign_root=str(target),active_run=None,stage='campaign')

    def step(self):
        {'bootstrap':self.bootstrap,'prepare_initial':self.initial,'prepare':self.prepare,
         'campaign':self.campaign,'verify':self.verify,'diagnose':self.diagnose}[self.state['stage']]()

    def run(self):
        with campaign_lock(self.root,self.home) as lease:
            self.lease=lease
            self.state.update(status='running',pid=os.getpid(),blocker=None)
            self.event('mission_started',stage=self.state['stage'])
            repeated={}
            while True:
                try:
                    self.step()
                    repeated={}
                except TransientBackendError as exc:
                    self.event('mission_network_retry',reason=str(exc)[-3000:])
                    time.sleep(60)
                except Exception as exc:
                    reason=str(exc)
                    signature=self.state['stage']+':'+reason
                    repeated[signature]=repeated.get(signature,0)+1
                    self.state.update(feedback=reason,repair_count=self.state.get('repair_count',0)+1)
                    self.event('mission_diagnostic',stage=self.state['stage'],reason=reason,repeat=repeated[signature])
                    # Feedback returns to planning/diagnosis; never turn failed tests into passing ones.
                    if self.state['stage'] in {'prepare','diagnose'} and repeated[signature]<3:
                        continue
                    if self.state['stage']=='campaign' and self.state.get('active_run'):
                        self.state.update(stage='diagnose',diagnostic={'exception':reason})
                        continue
                    self.state.update(status='blocked',blocker=reason)
                    self.event('mission_blocked',reason=reason)
                    return
