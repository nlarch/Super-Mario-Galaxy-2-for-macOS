"""End-to-end synthetic demo: no game code or autonomous model calls."""
from pathlib import Path
import sys
from .backend import Simulated
from .engine import Engine, report


def demo(home: Path) -> dict:
    root = home / 'synthetic-source'
    root.mkdir(parents=True, exist_ok=False)
    (root / 'reference.txt').write_text('int decode(){ return 7; }\n')
    (root / 'decode.cpp').write_text('int decode(){ return 0; }\n')
    (root / 'matrix.cpp').write_text('int matrix(){ return 0; }\n')
    (root / 'main.cpp').write_text('int total(){ return 0; }\n')
    (root / 'link-test.cpp').write_text('int total(); int main(){return total()!=16;}\n')
    def compile_run(files, binary):
        return [{'kind': 'native', 'argv': ['/usr/bin/clang++', '-arch', 'arm64', *files, '-o', binary]},
                {'kind': 'behavior', 'argv': ['{workspace}/'+binary]}]
    (root / 'decode-test.cpp').write_text('int decode(); int main(){return decode()!=7;}\n')
    (root / 'matrix-test.cpp').write_text('int matrix(); int main(){return matrix()!=9;}\n')
    def task(key, inputs, editable, depends, checks, group):
        return {'id': key, 'mac_need': 'Synthetic native link milestone',
                'acceptance': 'ARM64 binary returns 0; synthetic only',
                'inputs': inputs, 'editable': [editable], 'depends_on': depends,
                'type_group': group, 'validators': checks, 'native_checks': checks}
    plan = {'version': 1, 'milestone': {'id': 'synthetic-arm64',
              'acceptance': 'Link and run two original tiny components on ARM64; no game progress'},
            'tasks': [
                task('decode', ['reference.txt', 'decode-test.cpp'], 'decode.cpp', [],
                     [{'kind': 'exact', 'original': str(root/'reference.txt'), 'candidate': 'decode.cpp'}]
                     +compile_run(['decode.cpp','decode-test.cpp'],'decode-test'), 'reader'),
                task('matrix', ['matrix-test.cpp'], 'matrix.cpp', [],
                     compile_run(['matrix.cpp','matrix-test.cpp'],'matrix-test'), 'matrix'),
                task('link', ['decode.cpp','matrix.cpp','link-test.cpp'], 'main.cpp', ['decode','matrix'],
                     compile_run(['decode.cpp','matrix.cpp','main.cpp','link-test.cpp'],'native-test'), 'host')
            ]}
    def candidate(path, content):
        return {'status': 'candidate', 'edits': [{'path': path, 'content': content}]}
    scripted = {
        'decode': [candidate('decode.cpp','int decode(){ return 1; }\n')]*3
                  +[candidate('decode.cpp','int decode(){ return 7; }\n')],
        'matrix': [candidate('matrix.cpp','int matrix(){ return 9; }\n')],
        'link': [candidate('main.cpp','int decode(); int matrix(); int total(){return decode()+matrix();}\n')]
    }
    runtime = home / 'runtime'
    run = Engine(root, runtime, plan, Simulated(scripted)).run()
    return report(runtime, run)
