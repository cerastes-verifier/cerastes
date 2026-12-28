# the three plants of briefing 2; each writes <name>.plant.vpr (and copies the map) and prints the changed line numbers
import re, shutil, sys
D = sys.argv[1] + '/'

def method_span(L, head):
    a = [i for i, l in enumerate(L) if l.startswith('method ' + head) and '__wf(' in l]
    assert len(a) == 1, (head, a)
    b = next((i for i in range(a[0] + 1, len(L)) if L[i] == '}'), None)
    return a[0], b

def save(name, L, changed):
    open(D + name + '.plant.vpr', 'w').write('\n'.join(L))
    shutil.copy(D + name + '.vpr.map', D + name + '.plant.vpr.map')
    print(name, 'lines', [i + 1 for i in changed])

# (1) keep_unheld: the post read's framing row (`==> false)`) gets the pre row's test of the requires range
name = 'forall_struct_old_other_leaf'
L = open(D + name + '.vpr').read().split('\n')
a, b = method_span(L, 'f_keep_unheld')
rows = [i for i in range(a, b) if L[i].lstrip().startswith('assert') and '_post(q0) } {' in L[i]]
post = [i for i in rows if L[i].endswith('==> false)')]
pre = [i for i in rows if i not in post]
assert len(post) == 2 and len(pre) == 2, (post, pre)
test = L[pre[0]][L[pre[0]].rindex('==> ((') + 4:-1]
assert test.startswith('(((block_of(loc(block_of(p_p__0), q0)) == block_of(p_p__0))'), test[:80]
for i in post:
    L[i] = L[i][:-len('false)')] + test + ')'
save(name, L, post)

# (2) types_unframed: the leaf's row `==> false)` gets a true place test that names no bound variable
name = 'forall_struct_types_unframed'
L = open(D + name + '.vpr').read().split('\n')
rows = [i for i, l in enumerate(L) if l.lstrip().startswith('assert') and l.endswith('==> false)')]
assert len(rows) == 1, rows
L[rows[0]] = L[rows[0]][:-len('false)')] + '(block_of(loc(block_of(p_p__0), offset_of(p_p__0))) == block_of(p_p__0)))'
save(name, L, rows)

# (3) sites_wrong: in the two guard methods' `__wf`, the guard's read becomes the other read of the same clause
name = 'forall_struct_sites_wrong'
L = open(D + name + '.vpr').read().split('\n')
changed = []
for head, old, new in (('f_guard_other_element', 'hv_e0_m1_pre <= 0', 'hv_e1_m1_pre <= 0'), ('f_guard_other_load', 'hv_2_m1_pre <= 0', 'hv_3_m1_pre <= 0')):
    heads = [i for i, l in enumerate(L) if l.startswith('method ' + head) and '__wf(' in l]
    assert len(heads) == 1, (head, heads)
    a = heads[0]
    b = next(i for i in range(a + 1, len(L)) if L[i] == '}')
    hit = [i for i in range(a, b) if old in L[i]]
    print(head, old, '->', new, [(i + 1, L[i].count(old)) for i in hit])
    assert hit
    for i in hit:
        L[i] = L[i].replace(old, new)
    changed += hit
save(name, L, changed)
