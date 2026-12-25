import concurrent.futures, random, re, sys, pathlib
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402
L = W / 'build/s14/s1/test-mutator-d/lane'
env = vm.silicon_env()
want = [('payload_unset', 'walk-step-dropped', 232), ('items_payload_unset', 'walk-step-dropped', 461),
        ('return_freed', 'walk-giveback-dropped', 321), ('later_return_cycle', 'walk-giveback-dropped', 439)]
def one(w):
    name, cls, line = w
    path = f'build/s14/s1/test-mutator-d/lane/t/tests/memory/negative/own_walk_{name}.c'
    case = vm.load_case(W / path, L / 'vpr', frozenset(vm.WALK_CLASSES))
    muts = vm.generate(case.lines, [], frozenset([cls]), positive=False)
    mut = [m for m in muts if m.line == line][0]
    text, map2 = vm.apply_mutant(case.lines, case.map_text, mut)
    p = L / 'tmp' / f'why_{name}.vpr'
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text)
    run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
    p.unlink()
    lines = text.split('\n')
    out = [f'== {name} {cls} V{line}']
    for e in run.errors:
        row = re.sub(r'loc\(member\((\w+), (\d)\), 0\)', r'\1.m\2', lines[e.line - 1].strip())
        out.append(f'   V{e.line} {vm.viper_id_of(e.message)}: {row[:150]}')
    return '\n'.join(out) + (f'\n   {run.problem}' if run.problem else '')
with concurrent.futures.ThreadPoolExecutor(4) as pool:
    print('\n'.join(pool.map(one, want)))
