from __future__ import annotations
import argparse
import json
from pathlib import Path
import shutil
import sys
import tempfile

from .backend import Codex
from .core import Refused, command, validate_plan
from .demo import demo
from .engine import Engine, report
from .tools import ghidra_export, ghidra_config


def main():
    parser = argparse.ArgumentParser(description='Galaxy 2 orchestration. Paused until explicit campaign launch.')
    parser.add_argument('--state', type=Path,
        default=Path.home()/'Library/Application Support/galaxy2-lab/orchestrator')
    sub = parser.add_subparsers(dest='action', required=True)
    supervise = sub.add_parser('supervise')
    supervise.add_argument('--root', type=Path, default=Path.cwd())
    supervise.add_argument('--policy', type=Path)
    supervise.add_argument('--mission', default='native-mac')
    supervise.add_argument('--activate-campaign', action='store_true')
    sub.add_parser('doctor')
    sub.add_parser('demo')
    validate = sub.add_parser('validate-plan')
    validate.add_argument('plan', type=Path)
    run = sub.add_parser('run')
    run.add_argument('plan', type=Path)
    run.add_argument('--policy', type=Path)
    run.add_argument('--root', type=Path, default=Path.cwd())
    run.add_argument('--activate-campaign', action='store_true')
    run.add_argument('--resume')
    status = sub.add_parser('status')
    status.add_argument('run')
    ghidra = sub.add_parser('ghidra-export')
    defaults = ghidra_config()
    for name in ('headless','project'):
        value = Path(defaults[name]).expanduser() if defaults.get(name) else None
        ghidra.add_argument('--'+name, type=Path, default=value, required=value is None)
    scripts_default = Path(defaults['scripts']).expanduser() if defaults.get('scripts') else Path(__file__).resolve().parent.parent/'ghidra'
    ghidra.add_argument('--scripts', type=Path, default=scripts_default)
    ghidra.add_argument('--output', type=Path, required=True)
    for name in ('name','program'):
        ghidra.add_argument('--'+name, default=defaults.get(name), required=not defaults.get(name))
    ghidra.add_argument('--address', required=True)
    args = parser.parse_args()
    if args.action == 'doctor':
        cli = shutil.which('codex')
        auth = command([cli,'login','status'], Path.cwd(), 15) if cli else None
        result = {'python': sys.version.split()[0], 'codex_cli': cli,
                  'chatgpt_login': bool(auth and 'ChatGPT' in auth['stdout']+auth['stderr']),
                  'api_fallback': False, 'campaign': 'paused',
                  'models': 'Catalog/inference probes are separate; no inference in doctor',
                  'native_tree': str(Path('native/CMakeLists.txt').resolve()),
                  'dependencies': 'Python standard library; reuse installed Codex/Wii/Ghidra/native tools'}
    elif args.action == 'demo':
        args.state.mkdir(parents=True, exist_ok=True)
        result = demo(Path(tempfile.mkdtemp(prefix='demo-', dir=args.state)))
    elif args.action == 'validate-plan':
        validate_plan(json.loads(args.plan.read_text()))
        result = {'valid': True, 'campaign': 'paused'}
    elif args.action == 'supervise':
        if not args.activate_campaign:
            raise Refused('Persistent mission requires explicit --activate-campaign')
        from .supervisor import Supervisor
        policy = json.loads((args.policy or args.root/'orchestration/policy.json').read_text())
        supervisor = Supervisor(args.root,args.state,Codex(),policy,args.mission)
        supervisor.run()
        result = supervisor.state
    elif args.action == 'run':
        if not args.activate_campaign:
            raise Refused('Campaign paused. This command needs an explicit future --activate-campaign launch')
        plan = json.loads(args.plan.read_text())
        policy = json.loads(args.policy.read_text()) if args.policy else None
        engine = Engine(args.root, args.state, plan, Codex(), policy)
        run_id = engine.run(activate=True, run_id=args.resume)
        result = report(args.state, run_id)
    elif args.action == 'status':
        result = report(args.state, args.run)
    else:
        result = ghidra_export(args.headless, args.project, args.name, args.program, args.address,
                               args.output, args.scripts, args.state/'locks')
    print(json.dumps(result, ensure_ascii=False, indent=2))
    if result.get('state') == 'blocked' or result.get('ok') is False:
        return 1
    return 0


if __name__ == '__main__':
    try:
        raise SystemExit(main())
    except (Refused, ValueError, OSError, KeyError) as exc:
        print(json.dumps({'error': str(exc), 'campaign': 'not launched or stopped'}), file=sys.stderr)
        raise SystemExit(2)
