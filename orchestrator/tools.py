from __future__ import annotations

import json
from pathlib import Path
import struct
from .core import Refused, command, digest, inside, lock


def ghidra_config() -> dict:
    path = Path(__file__).resolve().parent.parent / 'orchestration/toolchain.json'
    return json.loads(path.read_text()).get('ghidra', {}) if path.is_file() else {}


def dol_slice(dol: Path, address: int, length: int) -> bytes:
    if length <= 0:
        raise Refused('Reference length must be positive')
    with dol.open('rb') as source:
        header = source.read(0x100)
        if len(header) < 0x100:
            raise Refused('Truncated DOL')
        offsets = struct.unpack_from('>18I', header, 0)
        addresses = struct.unpack_from('>18I', header, 0x48)
        sizes = struct.unpack_from('>18I', header, 0x90)
        for offset, start, size in zip(offsets, addresses, sizes):
            if size and start <= address and address + length <= start + size:
                source.seek(offset + address - start)
                result = source.read(length)
                if len(result) == length:
                    return result
        raise Refused('Address outside mapped DOL sections')


def elf_section(path: Path, section: str) -> bytes:
    data = path.read_bytes()
    if data[:6] != b'\x7fELF\x01\x02':
        raise Refused('Expected ELF32 big-endian Wii object')
    shoff = struct.unpack_from('>I', data, 32)[0]
    size, count, names_index = struct.unpack_from('>HHH', data, 46)
    headers = [struct.unpack_from('>10I', data, shoff+i*size) for i in range(count)]
    names = headers[names_index]
    table = data[names[4]:names[4]+names[5]]
    for index, header in enumerate(headers):
        name = table[header[0]:].split(b'\0', 1)[0].decode()
        if name == section:
            # Raw equality cannot certify unresolved relocations.
            if any(h[1] in (4, 9) and h[7] == index and h[5] for h in headers):
                raise Refused('Selected ELF section has relocations; compare linked code/behavior')
            return data[header[4]:header[4]+header[5]]
    raise Refused('ELF section not found')


def check(spec: dict, workspace: Path) -> dict:
    kind = spec['kind']
    if kind == 'exact':
        candidate = inside(workspace, spec['candidate'])
        original = Path(spec['original'])
        reference = (dol_slice(original, int(spec['address'], 0), spec['length'])
                     if 'address' in spec else original.read_bytes())
        current = elf_section(candidate, spec['section']) if 'section' in spec else candidate.read_bytes()
        different = sum(a != b for a, b in zip(reference, current)) + abs(len(reference)-len(current))
        return {'ok': different == 0, 'kind': kind, 'different_bytes': different,
                'candidate_bytes': len(current), 'reference_bytes': len(reference),
                'candidate_sha256': digest(candidate), 'reference_sha256': digest(original)}
    if kind == 'objdiff':
        # Objdiff exit 0 means the comparison ran; it is NOT an acceptance verdict.
        report = inside(workspace, spec['report'])
        report.unlink(missing_ok=True)
        result = command([spec['executable'], 'diff', '-1', spec['original'],
                          '-2', str(inside(workspace, spec['candidate'])), '-o', str(report)],
                         workspace, spec.get('timeout_seconds', 60), sandbox=True)
        return {'ok': result['returncode'] == 0 and report.exists(), 'kind': kind,
                'diagnostic_only': True, 'report_sha256': digest(report),
                'report': str(report.relative_to(workspace)), **result}
    # Wii argv must be the component's pinned recipe, with provenance required.
    if kind == 'wii' and not all(spec.get(k) for k in ('compiler_version', 'recipe_source')):
        raise Refused('Wii check needs compiler_version and recipe_source')
    argv = [v.replace('{workspace}', str(workspace)) for v in spec['argv']]
    result = command(argv, workspace, spec.get('timeout_seconds', 120), sandbox=True)
    return {'ok': result['returncode'] == 0 and not result['timeout'], 'kind': kind, **result}


def validate(specs: list[dict], workspace: Path) -> list[dict]:
    if not any(s['kind'] in {'exact', 'behavior'} for s in specs):
        raise Refused('Require an exact or explicitly behavioral acceptance gate; compilation and objdiff diagnostics are insufficient')
    references = {str(Path(s['original']).resolve()): digest(Path(s['original']))
                  for s in specs if s['kind'] in {'exact', 'objdiff'}}
    results = []
    for spec in specs:
        result = check(spec, workspace)
        if any(digest(Path(p)) != h for p, h in references.items()):
            raise Refused('Reference changed during validation; evidence invalid')
        results.append(result)
    return results


def ghidra_export(headless: Path, project: Path, name: str, program: str,
                  address: str, output: Path, scripts: Path, locks: Path) -> dict:
    if not project.is_dir() or not (project / (name+'.gpr')).is_file():
        raise Refused('Persistent Ghidra project not found; no implicit import/analysis')
    # Ghidra GUI and external tools do not honor our locks; refuse their project locks too.
    if list(project.glob(name+'*.lock*')) or list((project / (name+'.rep')).glob('*.lock*')):
        raise Refused('Ghidra project open elsewhere; close it or export a separate saved copy')
    output.parent.mkdir(parents=True, exist_ok=True)
    key = __import__('hashlib').sha256(str((project/name).resolve()).encode()).hexdigest()[:20]
    with lock(locks / ('ghidra-'+key+'.lock')):
        output.unlink(missing_ok=True)
        argv = [str(headless), str(project), name, '-process', program,
                          '-readOnly', '-noanalysis', '-scriptPath', str(scripts),
                          '-postScript', 'ExportFunction.java', address, str(output)]
        config = ghidra_config()
        if config.get('scripts') and Path(config['scripts']).expanduser().resolve() == scripts.resolve():
            for filename, expected in config.get('script_sha256', {}).items():
                if Path(filename).name != filename or digest(scripts / filename) != expected:
                    raise Refused('Ghidra runtime script changed; refresh and verify the trusted snapshot')
        if config.get('java_home') and Path(config.get('headless', '')).expanduser().resolve() == headless.resolve():
            argv = ['/usr/bin/env', 'JAVA_HOME='+str(Path(config['java_home']).expanduser()), *argv]
        result = command(argv, scripts, 180)
        valid = False
        if result['returncode'] == 0 and not result['timeout'] and output.is_file():
            try:
                data = json.loads(output.read_text())
                valid = (int(data['entry'], 16) == int(address, 16)
                         and data['program'] == program.rsplit('/', 1)[-1]
                         and bool(data['pseudo_c']) and bool(data['instruction_bytes']))
            except (ValueError, KeyError, TypeError):
                pass
        return {'ok': valid,
                'artifact_sha256': digest(output), **result}
