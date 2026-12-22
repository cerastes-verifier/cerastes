#!/usr/bin/env python3
"""S11 Part U: give every heap program with a loop an unrelated counted allocation of each array-allocated element type.

Plan: .claude/plans/s11-loop-places.md, section 3, "Part U".  The claim tested: the appended function changes no outcome of a
function with a loop (only the array switch flips; the selected programs already declare `field tok`, so the heap switch does not).

    unit_switch.py select --vpr <base regen dir> [--out <list>]
    unit_switch.py apply  --root <detached checkout> --vpr <base regen dir> --manifest <tsv> [--files F ...] [--harness <dir>]
    unit_switch.py check  --root <checkout> --vpr <base regen dir> --manifest <tsv> --cerastes <frozen cerastes> [-j N] [--harness <dir>]
    unit_switch.py triage --root <checkout> --manifest <tsv> --log <run_tests.py output> [--out <md>]

`select`: the programs whose base Viper declares `field tok` and has a `while`.  Only `verified` and `error` tests keep Viper,
so only those are selected.
`apply`: appends, after the last line of each selected program, `#include <stddef.h>`, `#include <stdlib.h>` and one function
(APPENDED) that allocates and frees an array of each of the eight VIR integer types and a buffer of each character type.  No
existing line moves and no other byte changes: the `native-ok` line is KEPT.  The appended code is valid C23 and C++20 and
builds under `-Wall -Wextra -Werror`, and run_tests.py refuses a positive test that includes <cerastes.h> without `native-ok`
(policy_problem), so removing it (or replacing it by a comment) would turn every such program into a bad header.
`check` (no Silicon): lowers each appended program in each of its modes with the given binary and the `silicon_timeout` hook.
A program the front end or back end refuses with a diagnostic located in the appended lines is restored to its original bytes
and listed `skipped`.  Otherwise it requires: the appended function is in the Viper; its method has the whole-block
(quantified over `len(block_of(...))`) rows for every one of the value fields its allocations use; every `method` of the base
Viper is still a method of the new one (names compared without the `__<n>` index, counted).
`triage`: reads the output of `run_tests.py <changed files>` and lists, per program that did not keep its expectation, the
expected outcome against the actual, sorted into the plan's classes (the loop-or-outside judgement is left for the reader).

The tool edits files in place only in a git checkout with a detached HEAD, or below a directory named `u-scratch`; never in
the session worktree or the main checkout.
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

SESSION_WORKTREE = Path('/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11')
MAIN_CHECKOUT = Path('/home/mborland/Documents/cerastes/cerastes')

FUNCTION = 'cerastes_s11_unit_switch'
MARKER = '// S11 Part U: appended by unit_switch.py'
INTEGER_TYPES = ('signed char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned int', 'long long', 'unsigned long long')
CHARACTER_TYPES = ('char', 'signed char', 'unsigned char')


def early_return(name: str) -> list[str]:
    """Leaves the function when an allocation failed (every earlier one is freed, so nothing leaks).  Without it each unchecked
    `malloc` doubles Silicon's paths: eleven of them did not verify in 200 s; with it the function alone takes 17 s."""
    return [f'  if ({name} == NULL) {{', '    return 0;', '  }']


def appended_block() -> str:
    """The text appended to a program: two includes and one function, no annotation (so no dependency on <cerastes.h>)."""
    lines = [MARKER, '#include <stddef.h>', '#include <stdlib.h>', '',
             f'int {FUNCTION}(int cerastes_s11_n)', '{',
             '  if (cerastes_s11_n < 1 || cerastes_s11_n > 100) {', '    return 0;', '  }']
    for k, t in enumerate(INTEGER_TYPES):
        lines.append(f'  {t} *cerastes_s11_a{k} = ({t} *)malloc(cerastes_s11_n * sizeof({t}));')
        lines += early_return(f'cerastes_s11_a{k}')
        lines.append(f'  free(cerastes_s11_a{k});')
    for k, t in enumerate(CHARACTER_TYPES):
        # the bare byte count (record 0075 item 13): the form of a character buffer
        lines.append(f'  {t} *cerastes_s11_c{k} = ({t} *)malloc(cerastes_s11_n);')
        lines += early_return(f'cerastes_s11_c{k}')
        lines.append(f'  free(cerastes_s11_c{k});')
    lines += ['  return 0;', '}']
    return '\n'.join(lines) + '\n'


def die(msg: str):
    sys.exit(f'unit_switch.py: {msg}')


def load_harness(harness: Path):
    """The checkout's own run_tests.py (header rules, verify command, environment)."""
    spec = importlib.util.spec_from_file_location('rt_unit_switch', harness / 'scripts' / 'run_tests.py')
    mod = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = mod
    spec.loader.exec_module(mod)
    return mod


def guard_root(root: Path):
    """Refuses to edit anything but a detached checkout or a u-scratch tree."""
    r = root.resolve()
    if r in (SESSION_WORKTREE.resolve(), MAIN_CHECKOUT.resolve()):
        die(f'{r} is the session worktree or the main checkout: never edited')
    if 'u-scratch' in r.parts:
        return
    top = subprocess.run(['git', '-C', str(r), 'rev-parse', '--show-toplevel'], capture_output=True, text=True)
    if top.returncode != 0 or Path(top.stdout.strip()).resolve() != r:
        die(f'{r} is not the top of a git checkout (nor below a u-scratch directory)')
    head = subprocess.run(['git', '-C', str(r), 'symbolic-ref', '-q', 'HEAD'], capture_output=True, text=True)
    if head.returncode == 0:
        die(f'{r} has a branch checked out ({head.stdout.strip()}); only a detached checkout is edited')


def base_vprs(vpr_dir: Path) -> dict[str, list[tuple[str, Path]]]:
    """Test path -> [(mode, base vpr)] from a regeneration directory's `<test path>.<mode>.vpr` names."""
    found: dict[str, list[tuple[str, Path]]] = {}
    for f in sorted(vpr_dir.rglob('*.vpr')):
        rel = f.relative_to(vpr_dir).as_posix()
        m = re.match(r'^(.*)\.(c23|c\+\+20)\.vpr$', rel)
        if m:
            found.setdefault(m.group(1), []).append((m.group(2), f))
    if not found:
        die(f'no <test>.<mode>.vpr file under {vpr_dir}')
    return found


_FIELD_TOK = re.compile(r'^field tok\b', re.MULTILINE)
_WHILE = re.compile(r'^\s*while \(', re.MULTILINE)


def select(vpr_dir: Path) -> list[str]:
    out = []
    for test, modes in sorted(base_vprs(vpr_dir).items()):
        texts = [p.read_text() for _, p in modes]
        if any(_FIELD_TOK.search(t) and _WHILE.search(t) for t in texts):
            out.append(test)
    return out


def read_manifest(path: Path) -> list[dict]:
    rows = []
    for line in path.read_text().splitlines():
        if not line or line.startswith('#'):
            continue
        test, modes, status, orig_lines = line.split('\t')
        rows.append({'test': test, 'modes': modes.split(','), 'status': status, 'orig_lines': int(orig_lines)})
    return rows


def write_manifest(path: Path, rows: list[dict]):
    path.write_text('# test\tmodes\tstatus\toriginal lines\n'
                    + ''.join(f"{r['test']}\t{','.join(r['modes'])}\t{r['status']}\t{r['orig_lines']}\n" for r in rows))


def cmd_select(a):
    tests = select(a.vpr)
    text = ''.join(t + '\n' for t in tests)
    if a.out:
        a.out.write_text(text)
    else:
        sys.stdout.write(text)
    print(f'{len(tests)} programs selected', file=sys.stderr)


def cmd_apply(a):
    guard_root(a.root)
    rt = load_harness(a.harness or a.root)
    selected = select(a.vpr)
    if a.files:
        missing = [f for f in a.files if f not in selected]
        if missing:
            die('not selected by the base Viper: ' + ', '.join(missing))
        selected = list(a.files)
    block = appended_block()
    plan = []
    for test in selected:
        f = a.root / test
        if not f.is_file():
            die(f'{test}: in the base Viper but not in {a.root}')
        data = f.read_bytes()
        if FUNCTION.encode() in data:
            die(f'{test}: already holds {FUNCTION} (applied twice?)')
        # The header as the harness reads it, without the rules that need the file's place in a tree.
        exp = rt.parse_header(data.decode('utf-8', 'surrogateescape'), f.suffix)
        if exp.kind not in ('verified', 'error'):
            die(f'{test}: kind {exp.kind} has no Viper; the base directory does not match the checkout')
        plan.append((test, f, data, exp.modes))
    rows = []
    for test, f, data, modes in plan:
        sep = b'' if data.endswith(b'\n') else b'\n'
        f.write_bytes(data + sep + block.encode())
        rows.append({'test': test, 'modes': modes, 'status': 'appended',
                     'orig_lines': len(data.decode('utf-8', 'surrogateescape').splitlines())})
    write_manifest(a.manifest, rows)
    print(f'{len(rows)} programs appended; manifest {a.manifest}')


def original_bytes(data: bytes) -> bytes:
    """The bytes before the appended block (a final newline added by `apply` stays: it moves no line)."""
    at = data.find(MARKER.encode())
    if at < 0:
        die('no appended block to restore')
    return data[:at]


def method_names(vpr_text: str) -> collections.Counter:
    """The methods by name without the `__<n>` sequence index, which renumbers when the appended function adds instances."""
    return collections.Counter(re.sub(r'__\d+(?=__wf$|$)', '', n) for n in re.findall(r'^method (\w+)\(', vpr_text, re.MULTILINE))


def method_body(vpr_text: str, prefix: str) -> list[str]:
    """The texts of the methods whose name starts with `prefix`."""
    chunks = re.split(r'(?m)^(?=method )', vpr_text)
    return [c for c in chunks if re.match(r'method ' + re.escape(prefix) + r'__\d+\(', c)]


def switch_problems(new_text: str) -> list[str]:
    """The appended function's method must hold the whole-block rows: the array switch is on."""
    bodies = method_body(new_text, 'f_' + FUNCTION)
    if not bodies:
        return [f'the Viper has no method f_{FUNCTION}__<n> (the function was not lowered)']
    body = '\n'.join(bodies)
    fields = set(re.findall(r'forall [^\n]*?len\(block_of\([^\n]*?\)\)\) ==> acc\(loc\(block_of\([^\n]*?\), k\)\.(v_\w+)', body))
    if len(fields) < len(INTEGER_TYPES):
        return [f'whole-block rows of only {len(fields)} value fields ({sorted(fields)}), not of the {len(INTEGER_TYPES)} integer types']
    return []


def check_one(rt, env, root: Path, vpr_dir: Path, row: dict, out: Path) -> tuple[str, list[str], str | None]:
    """(test, problems, skip reason)."""
    test = row['test']
    f = root / test
    exp = rt.parse_header(f.read_text(errors='surrogateescape'), f.suffix)
    base = dict((m, p) for m, p in base_vprs_cache[test])
    problems: list[str] = []
    for mode in row['modes']:
        vpr = out / f'{test}.{mode}.vpr'
        vpr.parent.mkdir(parents=True, exist_ok=True)
        cmd = [env['CERASTES_VERIFY'], 'verify', test, rt.VERIFY_STD_OPTIONS[mode], f'--keep-vpr={vpr}',
               *exp.verify_options, '--cerastes_verify_selftest=silicon_timeout']
        run = rt.run_in_group(cmd, env, rt.VERIFY_TIMEOUT_S, cwd=root)
        text = (run.stdout + run.stderr).decode('utf-8', 'surrogateescape')
        if run.returncode != 3 or 'Silicon did not finish within 0 seconds' not in text:
            lines = [int(m.group(1)) for m in re.finditer(r'(?:, line |' + re.escape(Path(test).name) + r':)(\d+)', text)]
            last = text.strip().splitlines()[-1:] or ['no output']
            if lines and all(n > row['orig_lines'] for n in lines):
                return test, [], f'{mode}: refused in the appended lines (status {run.returncode}): {last[0]}'
            problems.append(f'{mode}: status {run.returncode}: {last[0]}')
            continue
        new = vpr.read_text()
        problems += [f'{mode}: {p}' for p in switch_problems(new)]
        if mode not in base:
            problems.append(f'{mode}: no base Viper')
            continue
        lost = method_names(base[mode].read_text()) - method_names(new)
        if lost:
            problems.append(f'{mode}: methods of the base Viper (by name, counted) not in the new one: {sorted(lost)[:6]}')
    return test, problems, None


base_vprs_cache: dict[str, list[tuple[str, Path]]] = {}


def cmd_check(a):
    guard_root(a.root)
    harness = a.harness or a.root
    rt = load_harness(harness)
    env = rt.load_env()
    env['CERASTES_VERIFY'] = str(a.cerastes.resolve())
    env['CERASTES_FE'] = str(a.cerastes.resolve().parent / 'cerastes-fe')
    rt.install_stop_handlers()
    base_vprs_cache.update(base_vprs(a.vpr))
    rows = read_manifest(a.manifest)
    todo = [r for r in rows if r['status'] == 'appended']
    out = a.work.resolve()
    out.mkdir(parents=True, exist_ok=True)
    bad: dict[str, list[str]] = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        futures = {pool.submit(check_one, rt, env, a.root.resolve(), a.vpr, r, out): r for r in todo}
        for fut in concurrent.futures.as_completed(futures):
            test, problems, skip = fut.result()
            row = futures[fut]
            if skip:
                f = a.root / test
                f.write_bytes(original_bytes(f.read_bytes()))
                row['status'] = 'skipped: ' + skip.replace('\t', ' ')
            elif problems:
                bad[test] = problems
    write_manifest(a.manifest, rows)
    skipped = [r for r in rows if r['status'].startswith('skipped')]
    for r in skipped:
        print(f"SKIPPED {r['test']}: {r['status']}")
    for t, ps in sorted(bad.items()):
        print(f'PROBLEM {t}')
        for p in ps:
            print(f'      {p}')
    print(f'\nchecked {len(todo)}, problems {len(bad)}, skipped {len(skipped)}')
    sys.exit(1 if bad else 0)


_RESULT = re.compile(r'^(PASS|FAIL|SKIP)\s+(.*)$')


def parse_log(text: str) -> dict[str, list[str]]:
    """run_tests.py output: result line -> the indented problem lines below it (FAIL only)."""
    failed: dict[str, list[str]] = {}
    current = None
    for line in text.splitlines():
        m = _RESULT.match(line)
        if m:
            current = m.group(2) if m.group(1) == 'FAIL' else None
            if current:
                failed[current] = []
        elif current and line.startswith('      '):
            failed[current].append(line.strip())
        else:
            current = None
    return failed


def cmd_triage(a):
    rt = load_harness(a.harness or a.root)
    rows = {r['test']: r for r in read_manifest(a.manifest)}
    log = a.log.read_text()
    failed = parse_log(log)
    stop, positive, moved = [], [], []
    for name, problems in sorted(failed.items()):
        test = re.sub(r'\s*[\[(].*$', '', name).strip()
        if test not in rows:
            moved.append((name, '?', problems, 'not in the manifest'))
            continue
        text = (a.root / test).read_text(errors='surrogateescape')
        exp = rt.parse_header(text, Path(test).suffix)
        expected = 'verified' if exp.kind == 'verified' else '; '.join(f'error {e.category} @ L{e.line}' for e in exp.errors)
        pins = ' '.join(re.findall(r'^// Pins: (.*)$', text, re.MULTILINE))
        false_alarm = re.search(r'false alarm', pins, re.IGNORECASE) is not None
        # run_tests.py's own words for a must-fail program that verified
        verifies = exp.kind == 'error' and any('but the program verified' in p for p in problems)
        entry = (name, expected, problems, 'Pins: false alarm' if false_alarm else '')
        if verifies:
            (positive if false_alarm else stop).append(entry)
        elif exp.kind == 'verified':
            positive.append(entry)
        else:
            moved.append(entry)
    out = ['# Part U: the unit-switch sweep, triage', '',
           f"Programs: {sum(r['status'] == 'appended' for r in rows.values())} appended, "
           f"{sum(r['status'].startswith('skipped') for r in rows.values())} skipped; FAIL lines in the log: {len(failed)}.", '',
           'Classes (plan, Part U): (A) a must-fail program that verifies: STOP (unless its Pins say false alarm: then listed); '
           '(B) a positive that fails or an error that moves: reduce; in a loop\'s places or clauses (owners\' included) -> a '
           'finding for Part A; through item 17\'s rows outside a loop (per-type `free` rows, `len == 1` user rows) -> not built.', '']
    for title, entries in (('A. A must-fail program may verify (check each: STOP)', stop),
                           ('B1. A positive (or a listed false alarm) that changes', positive),
                           ('B2. An error that moves or changes', moved)):
        out += [f'## {title}: {len(entries)}', '', '| program | expected | actual (run_tests) | note | class (loop / outside) |', '|---|---|---|---|---|']
        for name, expected, problems, note in entries:
            actual = '<br>'.join(p.replace('|', '\\|') for p in problems[:4])
            out.append(f'| `{name}` | {expected} | {actual} | {note} | TO DO |')
        out.append('')
    skipped = [r for r in rows.values() if r['status'].startswith('skipped')]
    out += [f'## Skipped: {len(skipped)}', ''] + [f"- `{r['test']}`: {r['status']}" for r in skipped]
    text = '\n'.join(out) + '\n'
    if a.out:
        a.out.write_text(text)
    else:
        sys.stdout.write(text)


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = p.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('select')
    s.add_argument('--vpr', type=Path, required=True)
    s.add_argument('--out', type=Path)
    s = sub.add_parser('apply')
    s.add_argument('--root', type=Path, required=True)
    s.add_argument('--harness', type=Path)
    s.add_argument('--vpr', type=Path, required=True)
    s.add_argument('--manifest', type=Path, required=True)
    s.add_argument('--files', nargs='+')
    s = sub.add_parser('check')
    s.add_argument('--root', type=Path, required=True)
    s.add_argument('--harness', type=Path)
    s.add_argument('--vpr', type=Path, required=True)
    s.add_argument('--manifest', type=Path, required=True)
    s.add_argument('--cerastes', type=Path, required=True)
    s.add_argument('--work', type=Path, required=True, help='directory for the appended programs\' Viper')
    s.add_argument('-j', '--jobs', type=int, default=1)
    s = sub.add_parser('triage')
    s.add_argument('--root', type=Path, required=True)
    s.add_argument('--harness', type=Path)
    s.add_argument('--manifest', type=Path, required=True)
    s.add_argument('--log', type=Path, required=True)
    s.add_argument('--out', type=Path)
    a = p.parse_args()
    {'select': cmd_select, 'apply': cmd_apply, 'check': cmd_check, 'triage': cmd_triage}[a.cmd](a)


if __name__ == '__main__':
    main()
