"""Assemble the close's documents from the drafts. usage: close_docs.py (reads drafts/values.json); idempotent: works from git HEAD's versions."""
import json, subprocess, pathlib
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16'); D = W/'build/s16/s2/drafts'
v = json.loads((D/'values.json').read_text())
def head(p): return subprocess.run(['git','-C',str(W),'show',f'HEAD:{p}'],capture_output=True,text=True,check=True).stdout
for n in ('h1','h4','h5','h8','status','plan-row','plan-done','done-row'): assert len((D/(n+'.md')).read_text().strip()) > 100, n + '.md is empty'
def fill(t):
    for k,x in v.items(): t = t.replace('@@'+k+'@@', x)
    assert '@@' not in t, t[t.index('@@')-80:t.index('@@')+60]
    return t
h = fill((D/'h1.md').read_text() + (D/'h4.md').read_text().rstrip('\n') + '\n\n' + (D/'h5.md').read_text() + (D/'h8.md').read_text())
(W/'internal/handoff.md').write_text(h)
st = head('internal/status.md'); entry = fill((D/'status.md').read_text())
i = st.index('## S16, session 1 (2026-12-22)')
(W/'internal/status.md').write_text(st[:i] + entry.rstrip('\n') + '\n\n' + st[i:])
p = head('plan.md'); lines = p.split('\n')
row = next(l for l in lines if l.startswith('| 10 | **S16'))
scope = next(l for l in lines if l.startswith('| **S16 Three older holes** |'))
p = p.replace(row, fill(v and (D/'plan-row.md').read_text().strip()))
p = p.replace(scope + '\n', '')
s11 = next(l for l in lines if l.startswith('| S11 The loop place of a pointer into'))
p = p.replace(s11, s11 + '\n' + fill((D/'plan-done.md').read_text().strip()))
a = 'The last change is the merge of M4.6\'s sessions 10 and\n11 into `main`'
assert p.count(a) == 1
p = p.replace(a, 'The last change is S16\'s close (2026-12-23: its row\ndone, its scope row moved to `internal/notes/done.md`); before it, the merge of M4.6\'s sessions 10 and 11 into `main`')
(W/'plan.md').write_text(p)
d = head('internal/notes/done.md'); dl = d.split('\n')
r = next(l for l in dl if l.startswith('| **S11 The loop place'))
d = d.replace(r, r + '\n' + fill((D/'done-row.md').read_text().strip()))
(W/'internal/notes/done.md').write_text(d)
print('handoff', h.count('\n'), 'lines; status entry', entry.count('\n'), 'lines; plan', len(p.encode()), 'bytes')
