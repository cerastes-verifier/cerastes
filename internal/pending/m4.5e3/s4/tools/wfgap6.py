"""Commit 6 (and any queue): kinds of `f__wf` rows over a ghost (root formal or global, member root path or not, state, row message) with no
kill in the queue; for each, one representative drop under the lint of LANE_ROOT.  Use: wfgap6.py queue..."""
import collections, json, os, re, subprocess, sys, pathlib
M = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(M))
import driver as d
res = collections.defaultdict(list)
killed = set()
for q in sys.argv[1:]:
    for l in open(M / 'mut' / f'{q}.jsonl'):
        r = json.loads(l)
        if r['cls'] != 'assert-dropped' or not r.get('method', '').endswith('__wf'):
            continue
        g = re.findall(r'hv[qa]_\w+?__((?:GB|p)_\w+?__\d+)((?:_r\d+)*)((?:_m\d+)*)_(pre|post)', r['text'])
        kind = (','.join(sorted({('global' if b.startswith('GB') else 'formal') + ('+member-array' if rp else '') for b, rp, _m, _s in g})) or 'no-ghost',
                ','.join(sorted({s for *_x, s in g})), r['cat'], r['msg'][:60])
        if r['kind'] in ('lost', 'verified'):
            killed.add(kind)
        res[kind].append(r)
env = dict(os.environ, CERASTES_JOBS='1', TMPDIR=str(M / 'tmp'))
work = M / 'tmp/wfgap'
work.mkdir(parents=True, exist_ok=True)
for kind, rs in sorted(res.items()):
    if kind in killed:
        continue
    r = rs[-1]
    name = os.path.basename(r['test'])
    case = d.load(name)
    mut = {(m.cls, m.line, m.desc): m for _n, _i, m in d.mutants(name, d.DROP, 'wf')}[(r['cls'], r['line'], r['desc'])]
    text, map_text = d.vm.apply_mutant(case.lines, case.map_text, mut)
    p = work / f'{name}.{r["mode"]}.vpr'
    p.write_text(text)
    pathlib.Path(str(p) + '.map').write_text(map_text)
    x = subprocess.run([sys.executable, str(d.rt.ROOT / 'scripts/lint_viper.py'), '-j', '1', str(p)], capture_output=True, text=True, env=env)
    print(kind, f'{len(rs)} rows', name[:-2], r['line'], 'lint', {0: 'CLEAN', 1: 'refused'}.get(x.returncode, 'error'), flush=True)
