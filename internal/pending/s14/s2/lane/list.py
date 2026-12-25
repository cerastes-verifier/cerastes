# the lane's test list: every verified or error test of the Part F sets as they stand now
import pathlib, sys, collections
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
pats = ['tests/memory/pred_walk_*', 'tests/memory/negative/pred_walk_*', 'tests/memory/own_walk_cond_flag*', 'tests/memory/own_walk_callback*',
        'tests/memory/negative/own_walk_cond_flag*', 'tests/memory/negative/own_walk_callback*']
out, skipped = [], []
for pat in pats:
    for p in sorted(W.glob(pat)):
        if p.suffix not in ('.c', '.cpp'):
            continue
        exp = [l.split('expect:')[1].strip() for l in p.read_text().split('\n') if l.startswith('// expect:')]
        (out if exp and exp[0].split()[0] in ('verified', 'error') else skipped).append(str(p.relative_to(W)))
(W / 'build/s14/s2/test-mutator-b/lane/list.txt').write_text('\n'.join(out) + '\n')
print(len(out), dict(collections.Counter('neg' if '/negative/' in x else 'pos' for x in out)), 'skipped', len(skipped))
