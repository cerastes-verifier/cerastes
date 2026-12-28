"""The lint's answer on every survivor of mut/*.jsonl (the whole file with the one mutant, not pruned): lint.jsonl, one line each.
The lint is the copy of HEAD's in ./scripts (session 4's lint-owner edits W's; re-run with --tree for W's)."""
import collections, json, os, pathlib, subprocess, sys

M = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(M))
import driver as d  # noqa: E402

lint = d.rt.ROOT / 'scripts/lint_viper.py' if '--tree' in sys.argv else M / 'scripts/lint_viper.py'
out = M / ('lint_tree.jsonl' if '--tree' in sys.argv else 'lint.jsonl')
done = set()
if out.exists():
    for l in open(out):
        r = json.loads(l)
        done.add((r['test'], r['cls'], r['line'], r['desc']))
work = M / 'tmp/lint'
work.mkdir(parents=True, exist_ok=True)
env = dict(os.environ, CERASTES_JOBS='1', TMPDIR=str(M / 'tmp'))
recs = []
only = [a for a in sys.argv[1:] if not a.startswith('--')]
for f in sorted((M / 'mut').glob('*.jsonl')):
    if only and f.stem not in only:
        continue
    recs += [json.loads(l) for l in open(f)]
muts = {}
n = 0
for r in recs:
    if r['cls'] == 'base' or r['kind'] not in ('same', 'trivial', 'passing') or (r['test'], r['cls'], r['line'], r['desc']) in done:
        continue
    name = os.path.basename(r['test']) if '/negative/' in r['test'] else 'pos:' + os.path.basename(r['test'])
    if name not in muts:
        d.load(name)
        all_ = d.mutants(name, d.DROP, 'wf') + d.mutants(name, frozenset(), 'facts')
        if not name.startswith('pos:'):
            all_ += d.mutants(name, d.DROP | d.WEAK)
        muts[name] = {(m.cls, m.line, m.desc): m for _n, _i, m in all_}
    mut = muts[name][(r['cls'], r['line'], r['desc'])]
    case = d.load(name)
    text, map_text = d.vm.apply_mutant(case.lines, case.map_text, mut)
    p = work / f'{name.replace(":", "_")}.{r["mode"]}.vpr'
    p.write_text(text)
    pathlib.Path(str(p) + '.map').write_text(map_text)
    res = subprocess.run([sys.executable, str(lint), '-j', '1', str(p)], capture_output=True, text=True, env=env, timeout=600)
    verdict = 'clean' if res.returncode == 0 else 'refused' if res.returncode == 1 else 'error'
    with open(out, 'a') as f:
        f.write(json.dumps(dict(test=r['test'], cls=r['cls'], line=r['line'], desc=r['desc'], verdict=verdict,
                                why=(res.stdout + res.stderr).strip().split('\n')[0][-400:])) + '\n')
    n += 1
print('linted', n)
