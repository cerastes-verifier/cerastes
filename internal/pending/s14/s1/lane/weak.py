import pathlib, shutil, subprocess
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
D = W / 'build/s14/s1/test-mutator-d/weak'
cases = {'old rule': ('ends = landing_jumps(code, a) or [a]', 'ends = [a]'),
         'jump before the walk forgotten': ('if any(g < top or any(', 'if any(any('),
         'all jumps instead of any': ('if any(g < top or any(', 'if all(g < top or any('),
         'any label taken for a return landing': ('if not text.startswith("label l_ret"):', 'if not text.startswith("label "):')}
for name, (old, new) in cases.items():
    tree = D / name.replace(' ', '_') / 'scripts'
    shutil.rmtree(tree.parent, ignore_errors=True)
    shutil.copytree(W / 'scripts', tree, ignore=shutil.ignore_patterns('testdata', '__pycache__', 'viper_tokens'))
    f = tree / 'viper_mutate.py'
    t = f.read_text()
    assert t.count(old) == 1, name
    f.write_text(t.replace(old, new))
    r = subprocess.run(['python3', str(tree / 'test_viper_mutate.py'), 'WalkTests'], capture_output=True, text=True, timeout=120)
    print(f'{name}: rc={r.returncode}', r.stderr.strip().split('\n')[-1])
    shutil.rmtree(tree.parent)
