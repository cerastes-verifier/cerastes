"""cmpjoin2.py <joined> <theirs> <ours> <sub>...: the join by ownership where no regeneration of the common ancestor exists (our merge base with 89aeba1843 is our
own Commit 3, 82d0ce86ce; our side since changed Commit 4's new tests and five refusal texts, nothing else: session 3's proof).  For every file of <joined>/<sub>:
theirs' if theirs has it with the same normalized text; else ours' (a file only we have, or one listed below); a file that is neither's is printed.
Every file that a side has and the joined tree lacks is printed too.  Normalization: internal/pending/s18/s2/tools/cmpjoin.py's."""
import re, sys
from pathlib import Path
P = [(re.compile(rb'\A# [^\n]*\n'), b''),
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_./-]*/(?=(?:cerastes|cerastes-fe)(?:[ :\n"\'`,)]|$))'), b'BIN/'),
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_./-]*?/(?=(?:tests|doc|include|scripts|src|third_party|internal)/)'), b'W/'),
     (re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/[A-Za-z0-9_.-]+/(?:build/[A-Za-z0-9_./-]*?/?(?:[A-Za-z0-9_.-]+-wt|merge|dev)/)?'), b'W/'),
     (re.compile(rb'/tmp/[A-Za-z0-9_.-]+'), b'/tmp/X'), (re.compile(rb'\b\d+\.\d+ ?s\b'), b'T')]
SKIP = {'MANIFEST', '.regen.lock'}
def text(p):
    t = p.read_bytes()
    for r, s in P:
        t = r.sub(s, t)
    return t
def files(d):
    return {str(p.relative_to(d)) for p in d.rglob('*') if p.is_file() and p.name not in SKIP}
J, T, O = (Path(a) for a in sys.argv[1:4])
for sub in sys.argv[4:]:
    fj, ft, fo = files(J / sub), files(T / sub), files(O / sub)
    n = {'both': 0, 'theirs': 0, 'ours new': 0, 'ours over theirs': 0, 'neither': 0}
    over, neither = [], []
    for f in sorted(fj):
        j = text(J / sub / f)
        t = text(T / sub / f) if f in ft else None
        o = text(O / sub / f) if f in fo else None
        if t == j:
            n['both' if o == j else 'theirs'] += 1
        elif o == j and t is None:
            n['ours new'] += 1
        elif o == j:
            n['ours over theirs'] += 1
            over.append(f)
        else:
            n['neither'] += 1
            neither.append((f, t is None, o is None))
    print('== %s: joined %d, theirs %d, ours %d | %s' % (sub, len(fj), len(ft), len(fo), ', '.join('%s %d' % kv for kv in n.items())))
    for f in over:
        print('  ours over theirs:', f)
    for f, nt, no in neither[:100]:
        print('  NEITHER:', f, '(theirs lacks it)' if nt else '', '(ours lacks it)' if no else '')
    for who, fs, other in (('theirs', ft, fo), ('ours', fo, ft)):
        miss = sorted(fs - fj)
        print('  in %s, not in the joined tree: %d' % (who, len(miss)))
        for f in miss[:40]:
            print('     ', f, '(the other side has it too)' if f in other else '')
