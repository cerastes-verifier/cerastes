import re, sys, pathlib
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1')
D = S / 'test-mutator-d'
for f in sorted((S / 'test-mutator/KEEPS/tests/memory/negative').glob('*.c')):
    m = re.match(r'// expect: rejected ((?:cerastes-)?\w+) @ L(\d+)', f.read_text().splitlines()[0])
    if f.stem.endswith('_strlen'):
        continue
    tag, line = m.group(1), m.group(2)
    for mode in ('c23', 'c++20'):
        txt = (D / 'keeps-out' / f'{f.stem}.{mode}.txt').read_text()
        rc = (D / 'keeps-out' / f'{f.stem}.{mode}.rc').read_text().strip()
        errs = re.findall(r'line (\d+): (?:catastrophic )?(error|warning)(?: #(\S+?))?: (.*)', txt)
        warned = [e for e in errs if e[1] == 'warning']
        es = [e for e in errs if e[1] == 'error']
        ok = rc == '2' and len(es) >= 1 and es[0][0] == line and es[0][2] == {'attr_requires_iteration_statement': '3605', 'wrong_entity_for_attribute': '1835'}.get(tag, tag) and not warned
        what = es[0][3] if es else txt.strip()[:200]
        what = what.replace(' is not supported by "cerastes verify" (decision 0037)', ' [0037]')
        print(f"{'OK ' if ok else 'BAD'} {f.stem[len('pred_keeps_reject_'):]:24s} {mode:5s} rc={rc} n={len(es)} L{es[0][0] if es else '-'}/{line} {es[0][2] if es else '-'} | {what}")
