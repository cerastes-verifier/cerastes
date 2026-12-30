"""The atom's value rows (record 0078 line 154, "The value: kept while ..."): the invariant rows `== aw_s*` (scalar leaf) and, for the
atom's array parts, `== old[..]`, dropped at once from each right test's Viper; a right test that then fails holds them."""
import concurrent.futures as cf
import sys
from pathlib import Path
M = Path(__file__).resolve().parent
sys.path.insert(0, str(M))
import hand
vm = hand.vm
env = vm.silicon_env()


def one(t):
    case = hand.positive_case(t)
    lines = {n for n, s in enumerate(case.lines, 1) if s.strip().startswith('invariant') and
             ('== aw_s' in s or ('== old[' in s and 'loc(member(v_c__' in s) or ('== old[' in s and 'loc(member(v_d__' in s) or ('== old[' in s and 'loc(member(v_p__' in s))}
    if not lines:
        return Path(t).name, 0, '-'
    mut = vm.lm.Mutant('assert-dropped', min(lines), 'value', drops=lines)
    text, map_text = vm.apply_mutant(case.lines, case.map_text, mut)
    path = hand.TMP / f'value_{Path(t).stem}.vpr'
    path.write_text(text)
    k, detail = vm.judge(case.expected, vm.run_silicon(path, env), vm.parse_map(map_text))
    return Path(t).name, len(lines), f'{k} {detail[:120]}'


hand.TMP.mkdir(parents=True, exist_ok=True)
with cf.ThreadPoolExecutor(6) as ex:
    for r in ex.map(one, sys.argv[1:]):
        print(*r)
