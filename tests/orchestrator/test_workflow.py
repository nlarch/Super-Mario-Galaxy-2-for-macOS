from pathlib import Path
import json
import sys
import tempfile
import threading
import time
import unittest
from unittest.mock import patch

from orchestrator.backend import Codex, Simulated, SCHEMA
from orchestrator.core import Refused, TransientBackendError, Store, inside, lock, validate_plan
from orchestrator.engine import Engine, report
from orchestrator.tools import validate, ghidra_export


def task(key='one', group='reader', deps=None):
    return {'id': key, 'mac_need': 'Host reader', 'acceptance': 'Known differential behavior',
            'inputs': [], 'editable': [key+'.txt'], 'depends_on': deps or [], 'type_group': group,
            'validators': [{'kind':'behavior','argv':[sys.executable,'-c',
                "from pathlib import Path; assert Path('"+key+".txt').read_text()=='correct'"]}],
            'native_checks': [{'kind':'behavior','argv':[sys.executable,'-c',
                "from pathlib import Path; assert Path('"+key+".txt').read_text()=='correct'"]}]}


def plan(*tasks):
    return {'version':1,'milestone':{'id':'test','acceptance':'Synthetic only'},'tasks':list(tasks)}


def candidate(key='one', text='correct'):
    return {'status':'candidate','edits':[{'path':key+'.txt','content':text}]}


class Workflow(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.base=Path(self.tmp.name)
        self.root=self.base/'root'; self.root.mkdir()
        self.home=self.base/'runtime'

    def tearDown(self):
        self.tmp.cleanup()

    def engine(self, p=None, backend=None, policy=None):
        return Engine(self.root,self.home,p or plan(task()),backend or Simulated({'one':[candidate()]}),policy)

    def events(self, run, kind):
        s=Store(self.home)
        result=[json.loads(r[0]) for r in s.db.execute('SELECT data FROM events WHERE run=? AND kind=?',(run,kind))]
        s.close(); return result

    def test_acceptance_and_no_invented_usage(self):
        run=self.engine().run(); r=report(self.home,run)
        self.assertEqual(r['state'],'completed'); self.assertEqual(r['integrated'],1)
        self.assertIsNone(r['cost_eur']); self.assertIsNone(r['observed_input_tokens'])
        self.assertFalse((self.root/'one.txt').exists())
        self.assertEqual((self.home/'runs'/run/'integration'/'one.txt').read_text(),'correct')
        self.assertFalse(r['milestone_behavior_verified'])

    def test_reviewer_only_after_automatic_success(self):
        run=self.engine(backend=Simulated({'one':[candidate(text='wrong'),candidate()]})).run()
        roles=[e['role'] for e in self.events(run,'model_completed')]
        self.assertEqual(roles,['coordinator','worker','worker','reviewer'])

    def test_stagnation_escalates_not_every_compile_error(self):
        run=self.engine(backend=Simulated({'one':[candidate(text='wrong')]*3+[candidate()]})).run()
        models=[e['model'] for e in self.events(run,'model_completed') if e['role']=='worker']
        self.assertEqual(models,['gpt-6-luna','gpt-6-luna','gpt-6.1-sol','gpt-6.1-sol'])
        handoff=self.events(run,'escalated')[0]['handoff']
        self.assertIn('measured_difference',handoff); self.assertIn('hypotheses',handoff)

    def test_complex_direct_sol(self):
        t=task(); t['complexity']='complex'
        run=self.engine(plan(t)).run()
        self.assertEqual([e['model'] for e in self.events(run,'model_completed') if e['role']=='worker'],['gpt-6.1-sol'])

    def test_rust_specialization_preserves_worker_limits_and_staging(self):
        t = task(); t['agent_role'] = 'rust-porting'; t['language'] = 'Rust'
        run = self.engine(plan(t)).run()
        self.assertEqual(report(self.home, run)['integrated'], 1)
        self.assertFalse((self.root/'one.txt').exists())
        t['agent_role'] = 'unbounded-rewrite'
        with self.assertRaises(Refused):
            validate_plan(plan(t))

    def test_rust_specialization_is_sent_to_provider_without_tools(self):
        backend = Codex.__new__(Codex)
        backend.executable = '/mock/codex'; backend.runtime = {'version': 'mock'}
        def fake(argv, workspace, timeout, stdin):
            self.assertIn('Rust porting specialization', stdin)
            self.assertIn('whole-game rewrite or speculative optimization', stdin)
            self.assertIn('complete replacement file text in edits', stdin)
            self.assertIn('Do not attempt tool use or report read-only filesystem access as a blocker', stdin)
            self.assertIn('shell_tool', argv)
            self.assertIn('--strict-config', argv)
            self.assertFalse(any('model_max_output_tokens=' in value for value in argv))
            answer = {'status':'blocked', 'summary':'mock', 'edits':[], 'facts':[],
                      'hypotheses':[], 'blocker':'mock', 'order':[]}
            self.assertEqual(set(answer), set(SCHEMA['required']))
            (workspace/'.answer.json').write_text(json.dumps(answer))
            return {'returncode':0, 'timeout':False, 'seconds':0, 'stdout':'', 'stderr':''}
        with patch('orchestrator.backend.command', side_effect=fake):
            result = backend.call('worker', 'gpt-6-luna', {'task': {'agent_role':'rust-porting'}}, self.root, {})
        self.assertEqual(result['answer']['status'], 'blocked')

    def test_backend_classifies_only_temporary_provider_errors_as_retryable(self):
        backend=Codex.__new__(Codex);backend.executable='/mock/codex';backend.runtime={'version':'mock'}
        transient={'returncode':1,'timeout':False,'seconds':0,'stdout':'HTTP 503 service unavailable','stderr':''}
        with patch('orchestrator.backend.command',return_value=transient):
            with self.assertRaises(TransientBackendError):
                backend.call('worker','gpt-6-luna',{'task':{}},self.root,{})
        quota={'returncode':1,'timeout':False,'seconds':0,'stdout':'quota exceeded; usage limit','stderr':''}
        with patch('orchestrator.backend.command',return_value=quota):
            with self.assertRaises(Refused) as caught:
                backend.call('worker','gpt-6-luna',{'task':{}},self.root,{})
            self.assertNotIsInstance(caught.exception,TransientBackendError)

    def test_attempt_budget_blocks_dependents(self):
        p=plan(task(),task('two','other',['one']))
        run=self.engine(p,Simulated({'one':[candidate(text='wrong')]*4})).run()
        states={t['id']:t['state'] for t in report(self.home,run)['tasks']}
        self.assertEqual(states,{'one':'blocked','two':'pending'})
        self.assertFalse((self.root/'one.txt').exists())

    def test_call_budget_is_hard(self):
        run=self.engine(policy={'max_task_calls':1}).run()
        self.assertEqual(report(self.home,run)['integrated'],0)
        self.assertEqual(len(self.events(run,'model_started')),2) # coordinator + worker, no review

    def test_coordinator_cannot_invent_tasks(self):
        class Invalid(Simulated):
            def call(self,*a,**kw):
                r=super().call(*a,**kw)
                if a[0]=='coordinator':r['answer']['order']=['invented']
                return r
        with self.assertRaises(Refused):self.engine(backend=Invalid({})).run()

    def test_review_rejection_never_integrates(self):
        class Reject(Simulated):
            def call(self,*a,**kw):
                r=super().call(*a,**kw)
                if a[0]=='reviewer':r['answer']['status']='reject'
                return r
        run=self.engine(backend=Reject({'one':[candidate()]*4})).run()
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_concurrent_source_change_preserved(self):
        root=self.root
        class Concurrent(Simulated):
            def call(self,*a,**kw):
                r=super().call(*a,**kw)
                if a[0]=='reviewer':(root/'one.txt').write_text('other session')
                return r
        run=self.engine(backend=Concurrent({'one':[candidate()]})).run()
        self.assertEqual((self.root/'one.txt').read_text(),'other session')
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_native_failure_preserves_source(self):
        t=task(); t['native_checks']=[{'kind':'behavior','argv':[sys.executable,'-c','raise SystemExit(1)']}]
        run=self.engine(plan(t)).run()
        self.assertFalse((self.root/'one.txt').exists())
        self.assertEqual(report(self.home,run)['accepted'],1) # accepted but not integrated

    def test_unauthorized_edits_blocked(self):
        run=self.engine(backend=Simulated({'one':[candidate('outside')]})).run()
        self.assertFalse((self.root/'outside.txt').exists())
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_parallelism_and_type_group_serialization(self):
        class Measured(Simulated):
            def __init__(self):
                super().__init__({k:[candidate(k)] for k in ['one','two','three','four','five']})
                self.active=0; self.peak=0; self.mutex=threading.Lock()
            def call(self,*a,**kw):
                if a[0]=='worker':
                    with self.mutex:self.active+=1; self.peak=max(self.peak,self.active)
                    time.sleep(.1)
                    with self.mutex:self.active-=1
                return super().call(*a,**kw)
        b=Measured(); run=self.engine(plan(task(),task('two','other'),task('three','reader'),
                                           task('four','texture'),task('five','archive')),b).run()
        self.assertEqual(b.peak,4)
        batches=self.events(run,'batch')
        self.assertFalse(any('one' in b and 'three' in b for b in batches))
        self.assertEqual(report(self.home,run)['integrated'],5)

    def test_unknown_usage_is_reported_but_does_not_stop_unlimited_run(self):
        class Unknown(Simulated):name='codex'
        run=self.engine(backend=Unknown({'one':[candidate()]}),policy={'max_run_calls':None,'max_task_calls':None,'max_task_tokens':None}).run(activate=True)
        self.assertEqual(report(self.home,run)['integrated'],1)
        self.assertFalse(report(self.home,run)['usage_complete'])

    def test_unknown_usage_stops_when_token_ceiling_cannot_be_enforced(self):
        class Unknown(Simulated):name='codex'
        run=self.engine(backend=Unknown({'one':[candidate()]}),policy={'max_task_tokens':100}).run(activate=True)
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_token_threshold_stops_result(self):
        class Counted(Simulated):
            def call(self,*a,**kw):
                r=super().call(*a,**kw);r['usage']={'input_tokens':20,'output_tokens':5};return r
        run=self.engine(backend=Counted({'one':[candidate()]}),policy={'max_task_tokens':10}).run()
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_paused_real_backend(self):
        class FakeReal(Simulated):name='codex'
        with self.assertRaises(Refused):self.engine(backend=FakeReal({})).run()
        self.assertFalse((self.home/'state.sqlite').exists())

    def test_resume_is_idempotent(self):
        e=self.engine(); run=e.run(); e.run(run_id=run)
        self.assertEqual(report(self.home,run)['model_calls_completed'],3)

    def test_time_budget_can_run_without_call_or_token_ceilings(self):
        e=self.engine(policy={'max_run_calls':None,'max_task_calls':None,
                              'max_task_tokens':None,'max_attempts':None})
        run=e.run()
        result=report(self.home,run)
        self.assertEqual(result['state'],'completed')
        self.assertEqual(result['model_calls_started'],3)

    def test_worker_blocker_is_handed_to_escalated_repair_attempt(self):
        blocked={'status':'blocked','summary':'missing manifest','blocker':'reference manifest omitted',
                 'facts':['The task packet is missing the manifest.'],'hypotheses':[],'edits':[]}
        e=self.engine(backend=Simulated({'one':[blocked,candidate()]}),
                      policy={'max_run_calls':None,'max_task_calls':None,'max_task_tokens':None,'max_attempts':None})
        run=e.run();result=report(self.home,run)
        self.assertEqual(result['tasks'][0]['state'],'integrated')
        self.assertEqual(result['model_calls_started'],4) # coordinator, worker, escalated repair, reviewer
        retry=self.events(run,'repair_retry_scheduled')[0]
        self.assertEqual(retry['from'],'gpt-6-luna')
        self.assertEqual(retry['to'],'gpt-6.1-sol')

    def test_unresolved_worker_blocker_stops_after_three_escalated_attempts(self):
        blocked={'status':'blocked','summary':'missing evidence','blocker':'reference absent',
                 'facts':[],'hypotheses':[],'edits':[]}
        e=self.engine(backend=Simulated({'one':[blocked,blocked,blocked]}),
                      policy={'max_run_calls':None,'max_task_calls':None,'max_task_tokens':None,'max_attempts':None})
        run=e.run();result=report(self.home,run)
        self.assertEqual(result['tasks'][0]['state'],'blocked')
        self.assertEqual(result['tasks'][0]['attempts'],3)
        self.assertEqual(len(self.events(run,'repair_retry_scheduled')),2)
        self.assertEqual(result['model_calls_started'],4) # coordinator plus three workers

    def test_private_inputs_are_staged_but_omitted_from_model_context(self):
        t=task();t['inputs']=['private-manifest.json'];t['private_inputs']=['private-manifest.json']
        validate_plan(plan(t))
        workspace=self.home/'context';workspace.mkdir(parents=True)
        (workspace/'private-manifest.json').write_text('sensitive local paths')
        packet=self.engine().context(t,workspace,1,{})
        self.assertNotIn('private-manifest.json',packet['current_code_and_reference'])
        t['private_inputs']=['not-declared.json']
        with self.assertRaises(Refused):validate_plan(plan(t))

    def test_graceful_deadline_leaves_unaccepted_task_resumable(self):
        class Stop(Refused):
            safe_stop=True
        class Stopping(Simulated):
            def call(self,role,*args,**kwargs):
                if role=='worker':raise Stop('deadline')
                return super().call(role,*args,**kwargs)
        e=self.engine(backend=Stopping({}))
        with self.assertRaises(Stop):e.run()
        result=report(self.home, self.engine_store_run())
        self.assertEqual(result['tasks'][0]['state'],'pending')

    def engine_store_run(self):
        from orchestrator.core import Store
        store=Store(self.home)
        try:return store.db.execute('SELECT id FROM runs ORDER BY rowid DESC LIMIT 1').fetchone()[0]
        finally:store.close()

    def test_interrupted_apply_requires_inspection(self):
        e=self.engine(); run=e.run(); s=Store(self.home)
        s.update(run,'one',state='applying',detail={'reason':'synthetic interruption'});s.close()
        with self.assertRaises(Refused):e.run(run_id=run)

    def test_symlinks_traversal_cycles_and_topology(self):
        (self.root/'escape').symlink_to(self.base)
        for name in ['../bad','/tmp/bad','.env','escape/leak']:
            with self.assertRaises(Refused):inside(self.root,name)
        with self.assertRaises(Refused):validate_plan(plan(task(deps=['one'])))
        with self.assertRaises(Refused):self.engine(policy={'max_workers':5})
        with self.assertRaises(Refused):self.engine(policy={'max_model_calls':5})

    def test_exclusive_lock(self):
        with lock(self.home/'resource.lock'):
            with self.assertRaises(Refused):
                with lock(self.home/'resource.lock'):pass

    def test_objdiff_cannot_be_only_proof(self):
        with patch('orchestrator.tools.check',return_value={'ok':True,'diagnostic_only':True}):
            with self.assertRaises(Refused):validate([{'kind':'objdiff'}],self.root)

    def test_ghidra_external_lock_refused(self):
        (self.root/'lab.gpr').touch();(self.root/'lab.gpr.lock').touch()
        with self.assertRaises(Refused):
            ghidra_export(Path('/absent'),self.root,'lab','main.dol','0x1',self.base/'out',self.root,self.home)

    def test_objdiff_plus_compile_is_not_acceptance(self):
        with self.assertRaises(Refused):
            validate([{'kind':'objdiff'}, {'kind':'command','argv':[sys.executable,'-c','pass']}],self.root)

    def test_candidate_cannot_modify_external_reference(self):
        reference=self.base/'oracle.txt';reference.write_text('correct')
        (self.root/'candidate.txt').write_text('wrong')
        proofs=validate([
            {'kind':'command','argv':[sys.executable,'-c',
                'from pathlib import Path; Path('+repr(str(reference))+').write_text("wrong")']},
            {'kind':'exact','candidate':'candidate.txt','original':str(reference)}],self.root)
        self.assertFalse(all(p['ok'] for p in proofs))
        self.assertEqual(reference.read_text(),'correct')

    def test_validation_cannot_mutate_sources(self):
        t=task();t['validators']=[{'kind':'behavior','argv':[sys.executable,'-c',
            'from pathlib import Path; Path("one.txt").write_text("altered")']}]
        run=self.engine(plan(t)).run()
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_failed_call_is_counted_as_unknown(self):
        class Fails(Simulated):
            def call(self,*a,**kw):
                if a[0]=='worker':raise Refused('synthetic infrastructure failure')
                return super().call(*a,**kw)
        run=self.engine(backend=Fails({})).run()
        r=report(self.home,run)
        self.assertEqual(r['model_calls_failed_or_incomplete'],1)
        self.assertFalse(r['usage_complete'])

    def test_transient_provider_error_retries_with_explicit_event(self):
        class Flaky(Simulated):
            def __init__(self):super().__init__({'one':[candidate()]});self.failed=False
            def call(self,role,*args,**kwargs):
                if role=='worker' and not self.failed:
                    self.failed=True;raise TransientBackendError('temporary network error')
                return super().call(role,*args,**kwargs)
        run=self.engine(backend=Flaky(),policy={'transient_backoff_seconds':0}).run()
        self.assertEqual(report(self.home,run)['state'],'completed')
        self.assertEqual(len(self.events(run,'model_retry_scheduled')),1)
        self.assertEqual(report(self.home,run)['model_calls_started'],4)

    def test_transient_retry_budget_stops_permanent_outage(self):
        class Down(Simulated):
            def __init__(self):super().__init__({})
            def call(self,role,*args,**kwargs):
                if role=='worker':raise TransientBackendError('temporary network error')
                return super().call(role,*args,**kwargs)
        run=self.engine(backend=Down(),policy={'max_transient_retries':2,'transient_backoff_seconds':0}).run()
        result=report(self.home,run)
        self.assertEqual(result['state'],'blocked')
        self.assertEqual(len(self.events(run,'model_retry_scheduled')),2)
        self.assertEqual(result['model_calls_started'],4)

    def test_verified_repair_lessons_are_reused_by_later_matching_task(self):
        second=task('two','reader')
        class Learns(Simulated):
            def __init__(self):super().__init__({'one':[candidate('one','wrong'),candidate('one')],
                                                'two':[candidate('two')]});self.seen=[]
            def call(self,role,model,packet,workspace,budget):
                if role=='worker' and packet['task']['id']=='two':
                    self.seen.extend(packet.get('verified_lessons',[]))
                return super().call(role,model,packet,workspace,budget)
        backend=Learns()
        run=self.engine(plan(task(),second),backend).run()
        self.assertEqual(report(self.home,run)['integrated'],2)
        self.assertEqual(len(backend.seen),1)
        self.assertEqual(backend.seen[0]['source_task'],'one')
        self.assertTrue(backend.seen[0]['failed_checks'])
        self.assertTrue(backend.seen[0]['accepted_hashes'])

    def test_resume_rejects_stale_source_and_report_exposes_it(self):
        (self.root/'one.txt').write_text('old')
        e=self.engine();run=e.run()
        (self.root/'one.txt').write_text('external edit')
        self.assertFalse(report(self.home,run)['source_checkpoint_current'])
        with self.assertRaises(Refused):e.run(run_id=run)
        self.assertEqual((self.root/'one.txt').read_text(),'external edit')

    def test_dependency_uses_private_integrated_sources(self):
        second=task('two','other',['one']);second['inputs']=['one.txt']
        second['validators'].append({'kind':'behavior','argv':[sys.executable,'-c',
            'from pathlib import Path; assert Path("one.txt").read_text()=="correct"']})
        run=self.engine(plan(task(),second),Simulated({'one':[candidate()],'two':[candidate('two')]})).run()
        self.assertEqual(report(self.home,run)['integrated'],2)
        self.assertFalse((self.root/'one.txt').exists())

    def test_staged_run_inherits_only_reviewed_private_base_artifacts(self):
        first=self.engine().run()
        second=task('two','other');second['inputs']=['one.txt']
        second['validators']=[{'kind':'behavior','argv':[sys.executable,'-c',
            'from pathlib import Path; assert Path("one.txt").read_text()=="correct" and Path("two.txt").read_text()=="correct"']}]
        second['native_checks']=second['validators']
        p=plan(second);p['base_run']=first
        run=Engine(self.root,self.home,p,Simulated({'two':[candidate('two')]})).run()
        self.assertEqual(report(self.home,run)['integrated'],1)
        self.assertEqual((self.home/'runs'/run/'integration'/'one.txt').read_text(),'correct')
        self.assertFalse((self.root/'one.txt').exists())

    def test_native_cannot_replace_trusted_review_checkpoint(self):
        t=task();t['native_checks']=[{'kind':'behavior','argv':[sys.executable,'-c',
            'from pathlib import Path; import json,hashlib; Path("one.txt").write_text("altered"); '
            'Path(".reviewed.json").write_text(json.dumps({"one.txt":hashlib.sha256(b"altered").hexdigest()}))']}]
        run=self.engine(plan(t)).run()
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_patches_apply_for_add_and_modify_with_or_without_final_newline(self):
        import subprocess
        for index,(before,after) in enumerate([(None,'correct'),(None,'correct\n'),('old','correct'),('old\n','correct\n')]):
            with self.subTest(before=before,after=after):
                root=self.base/('patch-root-'+str(index));root.mkdir()
                if before is not None:(root/'one.txt').write_text(before)
                checks=[{'kind':'behavior','argv':[sys.executable,'-c',
                    'from pathlib import Path; assert Path("one.txt").read_text()=='+repr(after)]}]
                t=task();t['validators']=checks;t['native_checks']=checks
                home=self.base/('patch-runtime-'+str(index))
                run=Engine(root,home,plan(t),Simulated({'one':[candidate(text=after)]})).run()
                self.assertEqual(report(home,run)['integrated'],1)
                patch_file=home/'runs'/run/'one'/'accepted.patch'
                check=subprocess.run(['git','apply','--check',str(patch_file)],cwd=root,capture_output=True,text=True)
                self.assertEqual(check.returncode,0,check.stderr)
                apply=subprocess.run(['git','apply',str(patch_file)],cwd=root,capture_output=True,text=True)
                self.assertEqual(apply.returncode,0,apply.stderr)
                self.assertEqual((root/'one.txt').read_text(),after)

    def test_oracles_cannot_overlap_editable(self):
        t=task();t['inputs']=['test.py'];t['editable'].append('test.py')
        t['validators']=[{'kind':'behavior','argv':[sys.executable,'test.py']}]
        with self.assertRaises(Refused):self.engine(plan(t))

    def test_behavior_script_must_be_immutable_input(self):
        t=task();t['validators']=[{'kind':'behavior','argv':[sys.executable,'test.py']}]
        with self.assertRaises(Refused):self.engine(plan(t))
        t['inputs']=['test.py'];self.engine(plan(t))

    def test_backend_mutation_of_input_is_refused_before_validation(self):
        (self.root/'oracle.txt').write_text('trusted')
        t=task();t['inputs']=['oracle.txt']
        class Mutates(Simulated):
            def call(self,*a,**kw):
                r=super().call(*a,**kw)
                if a[0]=='worker':(a[3]/'oracle.txt').write_text('altered')
                return r
        run=self.engine(plan(t),Mutates({'one':[candidate()]})).run()
        self.assertEqual(report(self.home,run)['integrated'],0)

    def test_deterministic_coordinator_reuses_dependencies_without_inference(self):
        p=plan(task(),task('two','other',['one']))
        run=self.engine(p,Simulated({'one':[candidate()], 'two':[candidate('two')]}),{'coordinator':'deterministic'}).run()
        self.assertEqual(report(self.home,run)['integrated'],2)
        self.assertEqual([e['role'] for e in self.events(run,'model_completed')],['worker','reviewer','worker','reviewer'])
        self.assertEqual([e['order'] for e in self.events(run,'coordinator_ordered')],[['one'],['two']])


if __name__=='__main__':unittest.main()
