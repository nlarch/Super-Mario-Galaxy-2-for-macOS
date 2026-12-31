import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from orchestrator.backend import Simulated
from orchestrator.core import Refused, campaign_lock
from orchestrator.engine import Engine, report
from orchestrator.supervisor import Supervisor, overlay_accepted


def make_plan(key):
    filename='native/'+key+'.txt'
    spec={'kind':'behavior','argv':['/usr/bin/python3','-c',f"from pathlib import Path; assert Path({filename!r}).read_text()=='correct'"]}
    task={'id':key,'mac_need':'Synthetic test only','acceptance':'Exact value under behavioral gate',
          'inputs':[],'editable':[filename],'validators':[spec],'native_checks':[spec],
          'provenance':['Analytic synthetic value'], 'depends_on':[]}
    return {'version':1,'milestone':{'id':key,'acceptance':'Synthetic only'},'tasks':[task]}


def candidate(key,text='correct'):
    return {'status':'candidate','edits':[{'path':'native/'+key+'.txt','content':text}]}


class MissionTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.base=Path(self.temp.name)
        self.root=self.base/'source';(self.root/'native').mkdir(parents=True)
        (self.root/'orchestration').mkdir()
        (self.root/'orchestration/toolchain.json').write_text('{}')
        self.home=self.base/'runtime'
        self.backend=Simulated({'one':[candidate('one')],'two':[candidate('two')]})
        self.supervisor=Supervisor(self.root,self.home,self.backend,{'max_attempts':1},'test')
        self.supervisor.state.update(current_root=str(self.root),regressions=[],stage='prepare')
    def tearDown(self):self.temp.cleanup()

    def prepare(self,key):
        root=self.supervisor.new_root()
        self.supervisor.accept_plan(root,make_plan(key),trusted=True)

    def test_queue_completion_requests_and_executes_next_milestone(self):
        s=self.supervisor
        with campaign_lock(self.root,self.home) as lease:
            s.lease=lease
            self.prepare('one');s.step();s.step()
            self.assertEqual(s.state['stage'],'prepare')
            self.assertEqual(len(s.state['history']),1)
            with patch.object(s,'prepare',lambda:self.prepare('two')):s.step()
            s.step();s.step()
        self.assertEqual(len(s.state['history']),2)
        self.assertEqual(s.state['stage'],'prepare')
        self.assertEqual((Path(s.state['current_root'])/'native/one.txt').read_text(),'correct')
        self.assertEqual((Path(s.state['current_root'])/'native/two.txt').read_text(),'correct')
        self.assertFalse((self.root/'native/one.txt').exists())

    def test_failed_campaign_diagnosis_tests_correction_and_relaunches_same_oracle(self):
        s=self.supervisor;self.backend.script['one']=[candidate('one','wrong')]
        with campaign_lock(self.root,self.home) as lease:
            s.lease=lease;self.prepare('one');original=s.state['plan']['tasks'][0]['validators']
            s.step();self.assertEqual(s.state['stage'],'diagnose')
            with patch.object(s,'model',return_value={'status':'approve','edits':candidate('one')['edits']}):s.step()
            self.assertEqual(s.state['stage'],'campaign')
            self.assertEqual(s.state['plan']['tasks'][0]['validators'],original)
            self.backend.script['one']=[{'status':'candidate','edits':[]}]
            s.step();s.step()
        self.assertEqual(s.state['stage'],'prepare');self.assertEqual(len(s.state['history']),1)
        events=[json.loads(x)['kind'] for x in (s.directory/'events.jsonl').read_text().splitlines()]
        self.assertIn('diagnosis_started',events);self.assertIn('correction_tested',events)

    def test_mission_lock_blocks_direct_engine_across_different_source_roots(self):
        other=self.base/'other';other.mkdir()
        with campaign_lock(self.root,self.home):
            with self.assertRaises(Refused):
                Engine(other,self.home,make_plan('one'),self.backend).run()
            with self.assertRaises(Refused):
                Supervisor(other,self.home,self.backend,{},'other').run()

    def test_lease_invalid_after_exit(self):
        with campaign_lock(self.root,self.home) as lease:pass
        with self.assertRaises(Refused):
            Engine(self.root,self.home,make_plan('one'),self.backend).run(lease=lease)

    def test_diagnosis_cannot_change_oracles(self):
        s=self.supervisor
        with campaign_lock(self.root,self.home) as lease:
            s.lease=lease;self.prepare('one');s.state['stage']='diagnose'
            with patch.object(s,'model',return_value={'edits':[{'path':'native/checks.py','content':'pass'}]}):
                with self.assertRaises(Refused):s.step()

    def test_unknown_or_weak_plan_rejected_before_worker(self):
        s=self.supervisor;root=s.new_root()
        with self.assertRaises(Refused):s.accept_plan(root,make_plan('one'))

    def test_persistent_restart_observes_completed_campaign(self):
        s=self.supervisor
        with campaign_lock(self.root,self.home) as lease:
            s.lease=lease;self.prepare('one');s.step()
        revived=Supervisor(self.root,self.home,self.backend,{},'test')
        self.assertEqual(revived.state['stage'],'verify')
        revived.step();self.assertEqual(revived.state['stage'],'prepare')

    def test_calibration_rejects_a_vacuous_accept_all_oracle(self):
        s=self.supervisor;root=s.new_root();p=make_plan('one')
        p['tasks'][0]['validators']=[{'kind':'behavior','argv':['/usr/bin/true']}]
        p['tasks'][0]['native_checks']=[{'kind':'behavior','argv':['/usr/bin/true']}]
        p['calibration_cases']=[{'task':'one','edits':candidate('one')['edits'],'expect_pass':True},
                                {'task':'one','edits':candidate('one','wrong')['edits'],'expect_pass':False}]
        with self.assertRaises(Refused):s.calibrate(root,p)

    def test_calibration_accepts_positive_and_behavioral_negative(self):
        s=self.supervisor;root=s.new_root();p=make_plan('one')
        p['calibration_cases']=[{'task':'one','edits':candidate('one')['edits'],'expect_pass':True},
                                {'task':'one','edits':candidate('one','wrong')['edits'],'expect_pass':False}]
        s.calibrate(root,p)
        self.assertFalse((root/'native/one.txt').exists())

    def test_regression_mutation_is_detected(self):
        s=self.supervisor;root=s.new_root();(root/'native').mkdir(exist_ok=True)
        (root/'native/protected.rs').write_text('trusted')
        p=make_plan('one');p['tasks'][0]['validators']=[{'kind':'behavior','argv':['/usr/bin/python3','-c',"from pathlib import Path; Path('native/protected.rs').write_text('changed')"]}]
        with self.assertRaises(Refused):s.regress(root,p['tasks'])

    def test_rebase_refuses_concurrent_canonical_changes_and_preserves_checkpoint(self):
        p=make_plan('one');run=Engine(self.root,self.home,p,self.backend).run()
        checkpoint=self.home/'runs'/run/'source-checkpoint.json';before=checkpoint.read_bytes()
        (self.root/'native/one.txt').write_text('independent local work')
        target=self.supervisor.new_root()
        with self.assertRaises(Refused):overlay_accepted(self.home,run,target,canonical=self.root)
        self.assertEqual((self.root/'native/one.txt').read_text(),'independent local work')
        self.assertEqual(checkpoint.read_bytes(),before)

    def test_identical_top_tier_failures_return_to_supervisor_even_without_attempt_limit(self):
        p=make_plan('one');p['tasks'][0]['complexity']='structural'
        self.backend.script['one']=[candidate('one','wrong')]*4
        run=Engine(self.root,self.home,p,self.backend,{'max_attempts':None}).run()
        r=report(self.home,run)
        self.assertEqual(r['state'],'blocked');self.assertEqual(r['tasks'][0]['attempts'],3)
        self.assertIn('Repeated identical',json.loads(r['tasks'][0]['detail'])['reason'])
