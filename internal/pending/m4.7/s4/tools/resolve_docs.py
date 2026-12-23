"""Merge M: resolve the document conflicts (both sides kept; order by date)."""
import re, subprocess
def split(path):
    s = open(path).read()
    m = re.search(r'^<<<<<<< HEAD\n(.*?)^=======\n(.*?)^>>>>>>> main\n', s, re.S | re.M)
    assert m and s.count('<<<<<<< ') == 1, path
    return s[:m.start()], m.group(1), m.group(2), s[m.end():]
def sections(t):
    parts = re.split(r'(?m)^(?=## )', t)
    assert parts[0].strip() == '', parts[0][:80]
    return [p.rstrip('\n') + '\n\n' for p in parts[1:]]
# status.md: newest first, interleaved
a, ours, theirs, z = split('internal/status.md')
o, t = sections(ours), sections(theirs)
assert len(o) == 4 and len(t) == 5
order = [o[0], t[0], t[1], t[2], o[1], t[3], o[2], o[3], t[4]]
open('internal/status.md', 'w').write(a + ''.join(order) + z.lstrip('\n'))
# questions.md, the notes: main's first, then ours
for p in ('internal/questions.md', 'internal/notes/m8.md', 'internal/notes/m4.8.md', 'internal/notes/process.md'):
    a, ours, theirs, z = split(p)
    open(p, 'w').write(a + theirs.rstrip('\n') + '\n\n' + ours.strip('\n') + '\n' + (('\n' + z.lstrip('\n')) if z.strip() else ''))
# plan.md
s = open('plan.md').read()
hunks = list(re.finditer(r'^<<<<<<< HEAD\n(.*?)^=======\n(.*?)^>>>>>>> main\n', s, re.S | re.M))
assert len(hunks) == 2
head = """planning sessions and the orchestrator read it and agents do not. The last change is Merge M of the branch `m4.7`
(2026-12-23, session 4: M4.6's and S11's rows as `main` has them); before it, the merge of M4.6's sessions 10 and 11 into
`main` (2026-12-22: the row closed after eleven sessions), M4.7's session 3 (2026-12-22: its row, three sessions used, the
parts of four done), the planning of S16 and S11's close (both 2026-12-22: S11's row done, its scope row moved to
`internal/notes/done.md`), M4.7's planning and its session 1 (2026-12-21: its row at nine sessions, likely eleven;
questions 700 to 722; the "Questions" line of "Running a session"); before them, the planning of M4.6 (2026-12-15: its row
at eight sessions, likely nine, the new row S15, questions 580 to 594; the finished sessions' scope rows moved to
`internal/notes/done.md`); the changes before it are in `git log -- plan.md`, and the long rows and lists that left this
file are in `internal/notes/`. Earlier states: `git show ba090a85:plan.md` (before the planning of M4.6), `git show
2bd31a32:plan.md` (before the re-plan of 2026-12-04), `git show 840576e6:plan.md` (before the re-plan of 2026-12-01),
`git show 1fcc43b:plan.md` (the finished milestones' plans and appendices). The milestones were renumbered on 2026-10-20
(the rest of C became M4; generic templates M5, concepts M6, C++ memory M7, inventory M8, evaluation M9).
"""
ours2, theirs2 = hunks[1].group(1).splitlines(True), hunks[1].group(2).splitlines(True)
assert len(ours2) == 2 and len(theirs2) == 2 and ours2[1].startswith('| 2 |') and theirs2[0].startswith('| 1 |')
s = s[:hunks[0].start()] + head + s[hunks[0].end():hunks[1].start()] + theirs2[0] + ours2[1] + s[hunks[1].end():]
open('plan.md', 'w').write(s)
