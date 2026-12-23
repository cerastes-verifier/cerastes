"""Merge M (session 5): the document conflicts; both sides kept."""
import re, sys
W = sys.argv[1]
RX = re.compile(r'^<<<<<<< HEAD\n(.*?)^=======\n(.*?)^>>>>>>> main\n', re.S | re.M)
def rd(p): return open(f'{W}/{p}').read()
def wr(p, s):
    assert not re.search(r'^(<<<<<<<|=======$|>>>>>>>)', s, re.M), p
    open(f'{W}/{p}', 'w').write(s)
def one(p):
    s = rd(p); m = RX.findall(s); assert len(m) == 1, (p, len(m)); x = RX.search(s)
    return s[:x.start()], x.group(1), x.group(2), s[x.end():]
# status: newest first
a, o, t, z = one('internal/status.md')
os_ = [q.rstrip('\n') + '\n\n' for q in re.split(r'(?m)^(?=## )', o) if q.strip()]
ts_ = [q.rstrip('\n') + '\n\n' for q in re.split(r'(?m)^(?=## )', t) if q.strip()]
assert len(os_) == 2 and len(ts_) == 3
wr('internal/status.md', a + os_[0] + ''.join(ts_) + os_[1] + z.lstrip('\n'))
# questions, m8: main's (older start) after ours by number? the file is by session: ours (12-21..23), then S16, M5b
for p in ('internal/questions.md', 'internal/notes/m8.md', 'internal/notes/m4.8.md'):
    a, o, t, z = one(p)
    wr(p, a.rstrip('\n') + '\n\n' + o.strip('\n') + '\n\n' + t.strip('\n') + '\n' + ('\n' + z.lstrip('\n') if z.strip() else ''))
# notes m4.7: ours holds the old row in words; S16's section goes before "For M8"
p = 'internal/notes/m4.7.md'; a, o, t, z = one(p)
sec = t[t.index('## From S16, for Merge M'):].strip('\n') + '\n\n'
assert o.count('## For M8 (moved to') == 1
o = o.replace('## For M8 (moved to', sec + '## For M8 (moved to')
wr(p, a + o + z)
# plan.md: the header paragraph
p = 'plan.md'; a, o, t, z = one(p)
k = "planning sessions and the orchestrator read it and agents do not. The last change is M4.7's session 4\n(2026-12-23: its row; Merge M took M4.6's and S11's rows as `main` has them); before it, the merge"
assert o.startswith(k), o[:200]
o = o.replace(k, "planning sessions and the orchestrator read it and agents do not. The last change is the merge of S16's `main` into the\nbranch `m4.7` (2026-12-23, session 5: S16's row done, its scope row moved to `internal/notes/done.md`); before it, M4.7's session 4\n(2026-12-23: its row; Merge M took M4.6's and S11's rows as `main` has them); before it, the merge")
wr(p, a + o + z)
# handoff: the branch's own text (rewritten at the close)
p = 'internal/handoff.md'; s = rd(p); wr(p, RX.sub(lambda m: m.group(1), s))
