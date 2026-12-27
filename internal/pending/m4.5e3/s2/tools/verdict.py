"""verdict.py <file.vpr>: one Silicon run (viper_mutate's command) and the (category @ C line) the driver would print."""
import pathlib, sys
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm
path = pathlib.Path(sys.argv[1])
run = vm.run_silicon(path, vm.silicon_env(), timeout=280)
counts, problems = vm.map_errors(run.errors, vm.parse_map(pathlib.Path(str(path) + '.map').read_text()))
print(path.name, 'problem:' if run.problem else 'verified:' if run.verified else 'errors:', run.problem or '')
for (cat, _file, line), k in sorted(counts.items(), key=lambda x: x[0][2]):
    print(f'  {cat} @ L{line}' + (f' x{k}' if k > 1 else ''))
for p in problems:
    print('  PROBLEM', p)
print(f'  wall {run.wall:.1f}s')
