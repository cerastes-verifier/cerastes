import json, pathlib, re, sys
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402
D = W / 'build/s14/s2/test-mutator-c'
env = vm.silicon_env()
case = vm.load_case(W / 'tests/memory/pred_walk_inner_not_run.c', D / 'vpr-inr', frozenset(vm.WALK_CLASSES))
assert not isinstance(case, str), case
tmp = D / 'tmp' / 'gdrop1'
tmp.mkdir(parents=True, exist_ok=True)
def run(lines, tag):
    p = tmp / f'{tag}.vpr'
    p.write_text('\n'.join(lines))
    r = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    p.unlink()
    kind, detail = vm.judge(case.expected, r, case.rows)
    print(tag, kind, detail[:200], [case.lines[e.line - 1].strip()[:90] for e in r.errors[:2]])
run(case.lines, 'base')
for i, line in enumerate(case.lines):
    if re.match(r'\s*if \(.*w_r_\d+ && .*--\*', line):
        new, n = re.subn(r'\b(w_r_\d+) && ', '', line, count=1)
        assert n == 1
        lines = list(case.lines); lines[i] = new
        run(lines, f'w_r-dropped-L{i + 1}-' + re.search(r'w_c_\d+', line).group(0))
