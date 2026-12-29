"""Sort the unkilled groups of the complete run into a (redundant), b (held by the lint), d (older row): the 45-file judgements carry over by row text; the groups new since then are sorted by the row's kind."""
import collections
import re
from pathlib import Path

S = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6')
older45 = {6, 7, 8, 12, 13, 16, 18, 20, 28, 29, 34, 35, 36, 37, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 85}


def blocks(p):
    for b in re.split(r'(?m)^## ', p.read_text())[1:]:
        head, desc, row = (b.split('\n') + ['', ''])[:3]
        yield head.split(' ')[0], head, desc, row


def kind(cls, row, desc, carried):
    if cls == 'exhale-dropped':
        return 'd' if 'acc(v_v__1.v_int)' in row + desc or 'acc(v_u__0.v_int)' in row + desc else 'b'
    if cls in ('freeze-exit-write', 'freeze-dropped'):
        return 'b'
    if cls == 'freeze-doubled':
        return 'a'
    if cls == 'clause-dropped':
        return 'd'
    if row in carried:
        return carried[row]
    # pointer and liveness obligations of one element, the same for any array of structures
    older = ('!= null)' , '< len(block_of(', ' != null', ') > none')
    if ('==> (forall' not in row and 'forall ' not in row and '!(((0 <' not in row and '!((t__5 > 0)' not in row
            and (row.endswith(' != null') or row.startswith(('assert offset_of(', 'assert none < (perm(lvloc', 'assert (perm(lvloc', 'assert (v_p__0 != null)'))
                 or re.match(r'assert perm\(lvloc\(block_of\(loc\(block_of\(v_x__0\), offset_of\(v_x__0\) \+ 1\)\)\)\.lv\) > none$', row))):
        return 'd'
    return 'a'


carried = {}
for i, (cls, _h, _d, row) in enumerate(blocks(S / 'test-mutator/m5/unkilled45.txt')):
    if row:
        carried[row] = 'd' if i in older45 else 'a'
table, new = collections.Counter(), []
for cls, head, desc, row in blocks(S / 'test-mutator/mut-e/unkilled.txt'):
    v = kind(cls, row, desc, carried)
    table[cls, v] += 1
    if row and row not in carried and v == 'd':
        new.append((head, row[:110]))
for c in sorted({c for c, _v in table}):
    print(f'{c:18}', {v: table[c, v] for v in 'abd' if table[c, v]}, sum(table[c, v] for v in 'abd'))
tot = collections.Counter()
for (c, v), n in table.items():
    tot[v] += n
print(dict(tot), sum(tot.values()))
for n in new:
    print('new d:', n[0].split(' [')[0], n[1])
