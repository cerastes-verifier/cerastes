import subprocess, os, ast, collections
# astcheck.py: every function, method, class attribute and module assignment of every script, joined against base and sides.
# One side changed it: the join must hold that side's.  None: the base's.  Several: listed.
T = os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(T, 'lines.py')).read().split("print('files changed")[0])
def defs(text):
    out = {}
    def walk(body, where):
        for n in body:
            if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef)):
                out[where + n.name] = ast.dump(n)
            elif isinstance(n, ast.ClassDef):
                out[where + n.name] = 'class'
                walk(n.body, where + n.name + '.')
            elif isinstance(n, (ast.Assign, ast.AnnAssign, ast.AugAssign)):
                t = n.targets[0] if isinstance(n, ast.Assign) else n.target
                out[where + ast.unparse(t)] = ast.dump(n)
    walk(ast.parse(text).body, '')
    return out
files = [f for f in git('ls-tree', '-r', '--name-only', 'HEAD', 'scripts/').split() if f.endswith('.py') and 'testdata' not in f]
for f in files:
    joined = defs(open('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/' + f).read())
    per = {}
    for n, r in sides.items():
        b, s = show(bases[n], f), show(r, f)
        if s is None: continue
        per[n] = (defs(b) if b else {}, defs(s))
    if not any(b != s for b, s in per.values()): continue
    names = set(joined)
    for b, s in per.values(): names |= set(b) | set(s)
    for name in sorted(names):
        changed = {n: s.get(name) for n, (b, s) in per.items() if b.get(name) != s.get(name)}
        if not changed:
            bases_ = [b[name] for b, s in per.values() if name in b]
            want = bases_[0] if bases_ else None
            if joined.get(name) != want: print(f, name, 'unchanged by every side, joined differs', 'absent' if name not in joined else '')
        elif len(set(changed.values())) == 1:
            if joined.get(name) != next(iter(changed.values())): print(f, name, 'DIFFERS from', list(changed))
        else:
            print(f, name, 'several sides:', list(changed))
