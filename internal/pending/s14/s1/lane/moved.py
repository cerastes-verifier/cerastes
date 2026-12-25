# for each surviving walk-giveback-moved mutant: what the block was moved past (Viper statements, their C lines by the map)
import json, re, sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import analyze as a
def cmap(test, mode):
    m = {}
    for l in (a.L / 'vpr' / f'{test}.{mode}.vpr.map').read_text().split('\n'):
        f = l.split('\t')
        if len(f) >= 7 and f[0].isdigit():
            m.setdefault(int(f[0]), int(f[4]))
    return m
for r in a.muts:
    if r['cls'] != 'walk-giveback-moved' or r['verdict'] != 'survivor':
        continue
    code = a.vpr(r['test'], r['mode'])
    i = r['line'] - 1
    j = a.end_of(code, i)
    behind = int(re.search(r'behind line (\d+)', r['desc']).group(1)) - 1
    m = cmap(r['test'], r['mode'])
    src = (a.W / f"{r['test']}").read_text().split('\n') if hasattr(a, 'W') else (pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14') / r['test']).read_text().split('\n')
    clines = sorted({m[k] for k in range(j + 2, behind + 2) if k in m})
    heads = [s.strip() for s in code[j + 1:behind + 1] if s.strip() and not s.strip().startswith(('assert', 'var '))]
    print(f"{a.short(r['test'])} V{r['line']}-{j+1} -> {behind+1}: C {clines} | {' ; '.join(h[:45] for h in heads[:3])}{' ...(%d)' % len(heads) if len(heads) > 3 else ''}")
    for n in clines[:3]:
        print(f"      L{n}: {src[n-1].strip()[:90]}")
