# drops exactly the row each must-fail test fails on (items 5 to 7) and judges the mutant as the tool does
import concurrent.futures, json, re, sys, pathlib
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import viper_mutate as vm  # noqa: E402
import classify as c  # noqa: E402
L = c.a.L
env = vm.silicon_env()
want = []
for name, kinds, ms, prob in c.out:
    for k, e in kinds:
        if k != 'other':
            want.append((name, k, e['vline']))
def one(w):
    name, kind, vline = w
    base = [r for r in c.a.bases if c.a.short(r['test']) == name][0]
    case = vm.load_case(W / base['test'], L / 'vpr', frozenset(vm.WALK_CLASSES))
    muts = [m for m in vm.generate(case.lines, [vline], frozenset(['assert-dropped'])) if m.line == vline]
    if not muts:
        return f'{name} | {kind} | V{vline} | no mutant'
    text, map2 = vm.apply_mutant(case.lines, case.map_text, muts[0])
    p = L / 'tmp' / f'row_{re.sub(chr(92)+"W", "_", name)}_{vline}.vpr'
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text)
    run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    p.unlink()
    kind2, detail = vm.judge(case.expected, run, case.rows)
    by = ''
    if kind2 == 'same':
        lines = text.split('\n')
        by = ' // '.join(re.sub(r'loc\(member\((\w+), (\d)\), 0\)', r'\1.m\2', lines[e.line - 1].strip())[:80] for e in run.errors[:2])
    return f'{name.replace("negative/own_walk_", "")} | {kind} | V{vline} | {kind2} {detail[:90]} {by}'
with concurrent.futures.ThreadPoolExecutor(4) as pool:
    for s in pool.map(one, want):
        print(s, flush=True)
