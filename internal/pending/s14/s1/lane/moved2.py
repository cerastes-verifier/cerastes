import re, sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import analyze as a
drop = {(r['test'], r['line']): r['verdict'] for r in a.muts if r['cls'] == 'walk-giveback-dropped'}
for r in a.muts:
    if r['cls'] != 'walk-giveback-moved' or r['verdict'] != 'survivor':
        continue
    code = a.vpr(r['test'], r['mode'])
    j = a.end_of(code, r['line'] - 1)
    behind = int(re.search(r'behind line (\d+)', r['desc']).group(1)) - 1
    passed = [s.strip() for s in code[j + 1:behind + 1] if s.strip()]
    pos = '' if 'negative' in r['test'] else 'POS '
    print(f"{pos}{a.short(r['test'])} V{r['line']} dropped-twin={drop.get((r['test'], r['line']))} passed {len(passed)}: {passed[0][:95]}")
