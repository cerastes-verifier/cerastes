"""cmpjoin.py <joined> <base> <name=dir> [<name=dir> ...]: each file of a joined proof tree must be the file of the one side that changed it.
A side is (directory of the same kind as <joined>); <base> is the common base's.  For every file: the sides whose text differs from the base's (or that
alone have it) are its owners; no owner: the joined file must equal the base's; one: that side's; two or more with one text: that text; else CONFLICT.
Deleted by a side: must be absent.  Paths of worktrees, checkouts, frozen binaries and temporary directories are normalized."""
import re, sys
from pathlib import Path
P = [(re.compile(rb'\A# [^\n]*\n'), b''),  # the command line that a refusal's text begins with
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_./-]*/(?=(?:cerastes|cerastes-fe)(?:[ :\n"\'`,)]|$))'), b'BIN/'),
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_./-]*?/(?=(?:tests|doc|include|scripts|src|third_party|internal)/)'), b'W/'),
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_.-]+/(?:build/[A-Za-z0-9_./-]*?/?(?:[A-Za-z0-9_.-]+-wt|merge|dev)/)?'), b'W/'),
     (re.compile(rb'/tmp/[A-Za-z0-9_.-]+'), b'/tmp/X'), (re.compile(rb'\b\d+\.\d+ ?s\b'), b'T')]
SKIP = {'MANIFEST', '.regen.lock'}
def text(p):
    t = p.read_bytes()
    for r, s in P: t = r.sub(s, t)
    return t
def files(d): return {str(p.relative_to(d)) for p in d.rglob('*') if p.is_file() and p.name not in SKIP}
J, B = Path(sys.argv[1]), Path(sys.argv[2])
# <name>-=<dir>: a side that is older than the base in part: a file it lacks counts as the base's, not as deleted
raw = [a.split('=', 1) for a in sys.argv[3:]]; older = {n[:-1] for n, _d in raw if n.endswith('-')}
sides = [(n.rstrip('-'), Path(d)) for n, d in raw]
fj, fb = files(J), files(B); fs = {n: files(d) for n, d in sides}
count = {}; bad = []
for f in sorted(fj | fb | set().union(*fs.values())):
    b = text(B / f) if f in fb else None
    own = [(n, text(d / f) if f in fs[n] else b if n in older else None) for n, d in sides]
    own = [(n, t) for n, t in own if t != b]
    j = text(J / f) if f in fj else None
    vals = {t for _n, t in own}
    if len(vals) > 1: bad.append(('CONFLICT ' + ','.join(n for n, _ in own), f)); continue
    want, who = (vals.pop(), '+'.join(n for n, _ in own)) if vals else (b, 'base')
    if j == want: count[who] = count.get(who, 0) + 1
    else: bad.append((f'not {who}\'s' + (' (absent in the joined tree)' if j is None else ' (absent there)' if want is None else ''), f))
print('files', len(fj), 'as their owner:', ', '.join(f'{k} {v}' for k, v in sorted(count.items())), '| not so:', len(bad))
seen = {}
for why, f in bad:
    k = (why, re.sub(r'(\.(c23|c\+\+20|c17|c11))?\.(vpr|txt)(\.map)?$', '', f)); seen[k] = seen.get(k, 0) + 1
for (why, f), n in sorted(seen.items())[:200]: print(f'  {why}: {f} [{n}]')
