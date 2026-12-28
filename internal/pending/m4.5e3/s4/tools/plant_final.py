#!/usr/bin/env python3
"""plant_final.py: the plants of the two new tests of mutator-final (Audit ML half 2, points 1 and 3).  Reads f2/vpr (the Viper of frozen m2), writes f2/plant."""
import sys
from pathlib import Path
here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parent / 'mutator-carriers'))
import plant_f3 as p3
p3.O = here / 'f2'


def rows(source, cline, category):
    L = p3.load(source)
    out = set()
    for r in (p3.O / 'vpr' / f'{source}.vpr.map').read_text().split('\n'):
        if r:
            f = r.split('\t')
            i = int(f[0]) - 1
            if f[4] == str(cline) and f[2] == category and L[i].lstrip().startswith(('assert', 'invariant')):
                out.add(i)
    return sorted(out)


def drop(name, source, lines):
    assert lines, name
    L = p3.load(source)
    p3.save(name, source, [l for i, l in enumerate(L) if i not in set(lines)], [], dropped=lines, note=f'dropped source lines {[i + 1 for i in lines]}')


def cline(source, mark):
    name = source.rsplit('.', 1)[0] + '.c'
    t = (here.parent / 'f2-wt' / 'tests' / 'memory' / 'negative' / name).read_text().split('\n')
    found = [i + 1 for i, l in enumerate(t) if l.endswith(mark)]
    assert len(found) == 1, mark
    return found[0]


for mode in ('c23', 'c++20'):
    tag = '' if mode == 'c23' else '_cxx'
    s = f'forall_member_two_clauses_wrong.{mode}'
    drop('p1_second_clause' + tag, s, rows(s, cline(s, '// <- two'), 'permission'))
    L = p3.load(s)
    drop('p2_current_read' + tag, s, [i for i in rows(s, cline(s, '// <- ens'), 'permission') if '==> false' in L[i]])
    s = f'forall_member_app_loop_wrong.{mode}'
    drop('p3_inloop_flags' + tag, s, rows(s, cline(s, '// <- unw'), 'uninitialized'))


def swap_b_for_a(name, source):
    """mutator-carriers' l1e on the split files: a check or a loop over s.b read over s.a, in every place of the lines that name a binder"""
    L = p3.load(source)
    lines = [i for i, l in enumerate(L) if 'q0' in l]
    changed = p3.sub(L, lines, [('member(v_s__0, 1)', 'member(v_s__0, 0)')])
    assert changed, name
    p3.save(name, source, L, changed)


swap_b_for_a('l1e_code_member_check', 'forall_member_two_arrays_wrong.c23')
swap_b_for_a('l1e_code_member_loop', 'forall_member_two_arrays_loop_wrong.c23')
s = 'forall_member_post_past_wrong.c23'
drop('p4_post_global', s, rows(s, cline(s, '// <- ensg'), 'permission'))
drop('p5_post_formal', s, rows(s, cline(s, '// <- ensf'), 'permission'))


def l3():
    """L3: the member part's test named through a temporary inside a pointer class's quantifier in a loop, narrowed by element 1 in every read chain"""
    source = 'forall_member_loop_alias_wrong.c23'
    L = p3.load(source)
    # the value chains alone: a narrowed flag chain says `uninitialized` for the element, which fails closed
    old = 'offset_of(loc(block_of(v_p__1), q0)) < 4)) ? loc(block_of(v_p__1), q0).v_int'
    new = 'offset_of(loc(block_of(v_p__1), q0)) < 4) && (offset_of(loc(block_of(v_p__1), q0)) != 1)) ? loc(block_of(v_p__1), q0).v_int'
    lines = [i for i, l in enumerate(L) if old in l]
    changed = p3.sub(L, lines, [(old, new)])
    assert changed
    p3.save('l3_loop_temporary', source, L, changed)


def l11():
    """L11: the member part's test inside the formal's quantifier of `after`, narrowed by a further conjunct (element 1), in the ensures and the return row of `after`"""
    source = 'forall_member_alias_wrong.c23'
    L = p3.load(source)
    old = '+ 4))) ? loc(block_of(p_p__1), q0).v_int'
    new = '+ 4)) && (offset_of(loc(block_of(p_p__1), q0)) != offset_of(loc(member(p_t__0, 1), 0)) + 1)) ? loc(block_of(p_p__1), q0).v_int'
    lines = [i for i in p3.methods(L, 'f_after') if L[i].lstrip().startswith(('ensures', 'assert forall q0')) and old in L[i]]
    changed = p3.sub(L, lines, [(old, new)])
    assert changed
    p3.save('l11_narrowed', source, L, changed)

l3()
l11()
