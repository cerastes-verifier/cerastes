"""close_docs.py <landed|held>: the notes, plan.md's row, the side-session note and questions 824 and 826 at the close; 'landed' or 'held' says what became of Part L."""
import sys, re
from pathlib import Path
L = sys.argv[1] == 'landed'
W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7'); C = W / 'build/m4.7/s6/close'
def rep(path, pairs):
    p = W / path; s = p.read_text()
    for o, n in pairs:
        assert s.count(o) == 1, (path, s.count(o), o[:80]); s = s.replace(o, n)
    p.write_text(s); print('edited', path)
for f, d in (('internal/notes/m8.md', 'm8.md'), ('internal/notes/m4.8.md', 'm48.md'), ('internal/notes/process.md', 'process.md')):
    p = W / f; s = p.read_text().rstrip('\n') + '\n'; add = (C / d).read_text()
    if 'From M4.7 session 6' not in s: p.write_text(s + add); print('appended', f)
rep('plan.md', [("**3 more before row 9** (the owner, 2026-12-23 and 2026-12-24; planned 2026-12-24, `.claude/plans/m4-7-sessions-6-to-8.md`): every stage of `check.sh` in parallel (first), questions 738 (unsound), 803 with both neighbours, 800, 801, 740's third form",
  "**3 more before row 9** (the owner; `.claude/plans/m4-7-sessions-6-to-8.md`): session 6 done (2026-12-24: the check in parallel, 738 with 821, 823, 827, 803's arguments, 800" + (", 801" if L else "; 801 built, waits for question 826") + "); left: 803's loops (7), 740's third form (8)")])
s = (W / 'internal/notes/side-sessions.md').read_text(); i = s.index("## The self-tests of `check.sh` in parallel")
(W / 'internal/notes/side-sessions.md').write_text(s[:i] + """## The full check in parallel (the owner, 2026-12-19 and 2026-12-23): built in M4.7's session 6

Record 0016 item 16; the facts: `internal/pending/m4.7/s6/harness-owner-report-0.md`, `-1.md`, `lint-owner-report-1.md`. **Left for a side session:** the stages side by side (question 808: the self-tests beside the tests stage, with a split job budget); a mode of `check.sh` that goes on after a red stage (813);
the lint's grouping pass (answer 659); Audit QL2's D1, D2 and N1; the longest single self-tests (near 300 s each) cut smaller.
"""); print('edited side-sessions')
s = (W / 'internal/notes/m4.7.md').read_text(); i = s.index("## For sessions 6 and 7 (the owner"); j = s.index("## Session 5 (2026-12-23): what a later session must know")
new = """## For sessions 7 and 8

The plan: `.claude/plans/m4-7-sessions-6-to-8.md`, §4 (B1 and B2: session 7; Q, D and the close: session 8). What session 6 adds: the handoff's §3, and
- **S63 passes** (`internal/pending/m4.7/s6/il-analyst-2-report-2.md`): the rows of a loop over a list held by reference, form by form; no new kind of row. Record item 23 is written from it.
- **Ten by-reference calls in one function** do not end in 290 s (`internal/pending/m4.7/s5/slow/`): the diagnosis is session 8's.
- **A rule about `static` locals is closed by a positive list** (`output_listed` in `vir.cpp`; record 0076 item 19): an extension of the outputs (session 8's getter that returns a callback) must show each listed output covered, class by class (`auditor-report-8.md` has the table).

"""
(W / 'internal/notes/m4.7.md').write_text(s[:i] + new + s[j:]); print('edited m4.7.md')
q = W / 'internal/questions.md'; t = q.read_text(); mark = '## M5b session 1 (2026-12-23; numbers 1010 on)'; assert t.count(mark) == 1
if '**826.' not in t:
    q.write_text(t.replace(mark, (C / ('q826-landed.md' if L else 'q826-held.md')).read_text() + '\n' + mark)); print('edited questions.md')
