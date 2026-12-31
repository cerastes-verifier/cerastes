#!/usr/bin/env python3
"""Part 2: the owed mutants of the rows' new must-fail tests, on the joined build.  Resumable: one results file a test, written by rename.
usage: MEM_ONE=24G S/tools/memrun python3 S/tmM/part2.py TREE FROZEN_DIR ENV_SH [list...]
  TREE        the checkout the frozen binary was built from (its scripts and tests are used)
  FROZEN_DIR  S/frozen/join1 (cerastes, cerastes-fe)
  ENV_SH      a build/env.sh that names CERASTES_JAVA, SILICON_JAR, Z3_EXE
  lists       default: p2-s19 p2-s21 p2-s15
The classes are all that drop or weaken a row (not vm.STRENGTHENING).  c23 Viper (c++20 where a test has no c23), rows of the expected lines.
A test under tests/long runs 3 mutants at once with 1800 s a run, the others 6 with 600 s; a run without a verdict is NOT MEASURED."""
import functools
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

S = Path(__file__).resolve().parent
tree, frozen, envsh = (Path(a).resolve() for a in sys.argv[1:4])
lists = [S / f'{n}.txt' for n in (sys.argv[4:] or ['p2-s19', 'p2-s21', 'p2-s15'])]
for line in envsh.read_text().split('\n'):
    m = re.match(r'export (CERASTES_JAVA|SILICON_JAR|Z3_EXE)="?([^"]*)"?$', line)
    if m:
        os.environ[m[1]] = m[2]
sys.path.insert(0, str(tree / 'scripts'))
import viper_mutate as vm  # noqa: E402

out = S / os.environ.get('P2_OUT', 'p2')
vpr, res, work = out / 'vpr', out / 'out', out / 'work'
res.mkdir(parents=True, exist_ok=True)
work.mkdir(parents=True, exist_ok=True)
os.environ['TMPDIR'] = str(work)
tests = [t for f in lists for t in f.read_text().split()]
# P2_OUT names another results folder (the join's new tests): it regenerates only the lists given
every = [t for n in (sys.argv[4:] if 'P2_OUT' in os.environ else ('p2-s19', 'p2-s21', 'p2-s15'))
         for t in (S / f'{n}.txt').read_text().split()]
if not vpr.is_dir():
    # regenerate all the lists' Viper once, without a prover
    subprocess.run([sys.executable, str(tree / 'scripts/regen_vpr.py'), '--out', str(vpr), '--cerastes', str(frozen / 'cerastes'), '-j', '4',
                    '--only', *[str(tree / t) for t in every]], check=True)
classes = ','.join(c for c in vm.CLASSES if c not in vm.STRENGTHENING)
run_silicon = vm.run_silicon
for t in tests:
    target = res / (t.replace('/', '__') + '.jsonl')
    if target.exists():
        continue
    long_ = t.startswith('tests/long/')
    vm.run_silicon = functools.partial(run_silicon, timeout=1800 if long_ else 600)
    tmp = target.with_suffix('.tmp')
    sys.argv = ['viper_mutate.py', '--vpr-dir', str(vpr), '--classes', classes, '--jobs', '3' if long_ else '6', '--out', str(tmp), str(tree / t)]
    print('##', t, flush=True)
    try:
        rc = vm.main()
    except SystemExit as e:
        rc = e.code
    if tmp.exists():
        tmp.rename(target)
    print('   rc', rc, flush=True)
shutil.rmtree(work, ignore_errors=True)
done = sorted(res.glob('*.jsonl'))
argv = ['viper_mutate.py', '--vpr-dir', str(vpr), '--classes', classes, '--owed', str(out / 'owed.md'),
        '--new-vs', str(S.parents[1] / 's1/base/vpr')]
for p in done:
    argv += ['--from-results', str(p)]
sys.argv = argv
print('owed: rc', vm.main(), 'from', len(done), 'result files')
