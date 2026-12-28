#!/usr/bin/env python3
"""plant_f2.py [name ...]: the plants of Commit 6's limits.  Reads f2/vpr/<source>.vpr, writes f2/plant/<name>.vpr (+ .map).  The lint's F2 rules were not there when this was written."""
import re, sys
import plant_f3 as p3

p3.O = p3.O / 'f2'
load, methods, ghost_decls, save, sub = p3.load, p3.methods, p3.ghost_decls, p3.save, p3.sub
FACTS = 'forall_member_facts_wrong.c23'


def wf_of(L, method):
    return next(i for i, l in enumerate(L) if l.startswith(f'method {method}__') and '__wf(' in l)


def add_tie(L, method, ghost, index, hv):
    """`requires <ghost>(<index>) == <hv>` after the ghost range lines of `<method>__wf`; returns (line inserted, line cloned)"""
    wf = wf_of(L, method)
    ranges = [i for i in range(wf, len(L)) if L[i].lstrip().startswith('requires forall s: Int ::')]
    end = next(j for j in range(wf, len(L)) if L[j] == '}')
    at = max(i for i in ranges if i < end)
    L.insert(at + 1, f'  requires {ghost}({index}) == {hv}')
    return at + 1, at


def swap_member(name, method, old_slot, new_slot, old_root, new_root, tie=True):
    """the clause over the member `old_slot` read as over `new_slot`: trigger, slot reads and ghost (the atoms' own tests stay), with the tie of the source's own read, element 0, that the new family gives"""
    L = load(FACTS)
    lines = methods(L, method) + ghost_decls(L, method)
    changed = sub(L, lines, [(f'loc({old_slot}, q0)', f'loc({new_slot}, q0)'), (f'__{old_root}_', f'__{new_root}_')])
    assert changed, name
    if not tie:
        save(name, FACTS, L, changed)
        return
    ghost = next(m.group(0) for i in ghost_decls(L, method) for m in [re.search(r'hvq_\w+__' + new_root + r'_pre', L[i])] if m)
    new, src = add_tie(L, method, ghost, 0, 'hv_e0_pre')
    changed = [i + (i >= new) for i in changed] + [new]
    save(name, FACTS, L, changed, inserted=[new], clone=[(new, src)])


GT = 'member(loc(GB_gt__0(), 0), 1)'
GU = 'member(loc(GB_gu__1(), 0), 1)'


def l1a():
    swap_member('l1a_p_for_q', 'f_two_pointers', 'member(p_p__0, 1)', 'member(p_q__1, 1)', 'p_p__0_r1', 'p_q__1_r1')


def l1b():
    swap_member('l1b_member_for_member', 'f_outer_to_inner', 'member(p_w__0, 1)', 'member(loc(member(p_w__0, 0), 0), 1)', 'p_w__0_r1', 'p_w__0_r0_r1')


def l1c():
    swap_member('l1c_global_for_global', 'f_two_globals', GT, GU, 'GB_gt__0_r1', 'GB_gu__1_r1')


def l1d():
    swap_member('l1d_global_for_param', 'f_global_beside_parameter', 'member(p_p__0, 1)', GT, 'p_p__0_r1', 'GB_gt__0_r1')


def tie_only(name, method, root):
    """the source's read, another element's scalar, tied into the family of `root` (the clause as it is)"""
    L = load(FACTS)
    ghost = next(m.group(0) for i in ghost_decls(L, method) for m in [re.search(r'hvq_\w+__' + root + r'_pre', L[i])] if m)
    new, src = add_tie(L, method, ghost, 0, 'hv_e0_pre')
    save(name, FACTS, L, [new], inserted=[new], clone=[(new, src)])


def l2a():
    tie_only('l2a_tie_other_index', 'f_second_element', 'p_p__0_r1')


def l2b():
    tie_only('l2b_tie_other_member', 'f_inner_to_outer', 'p_w__0_r0_r1')


def rows(source, cline, category=None):
    """0-based lines of `source` whose map rows stand at C line `cline` (of `category`), assert and invariant lines only"""
    L = load(source)
    out = set()
    for r in (p3.O / 'vpr' / f'{source}.vpr.map').read_text().split('\n'):
        if r:
            f = r.split('\t')
            i = int(f[0]) - 1
            if f[4] == str(cline) and f[2] != 'internal' and (category is None or f[2] == category) and L[i].lstrip().startswith(('assert', 'invariant')):
                out.add(i)
    return sorted(out)


def drop(name, source, lines):
    assert lines, name
    L = load(source)
    N = [l for i, l in enumerate(L) if i not in set(lines)]
    save(name, source, N, [], dropped=lines, note=f'dropped source lines {[i + 1 for i in lines]}')


def framing(source, method):
    """the framing rows of `<method>__wf` (the `assert` lines that name a ghost)"""
    L = load(source)
    wf = wf_of(L, method)
    end = next(j for j in range(wf, len(L)) if L[j] == '}')
    return [i for i in range(wf, end) if L[i].lstrip().startswith('assert') and 'hvq_' in L[i] and 'forall q0' in L[i]]


CW = 'forall_member_contract_wrong.c23'


def l3a():
    drop('l3a_past', CW, framing(CW, 'f_past'))


def l3b():
    drop('l3b_no_atom', CW, framing(CW, 'f_no_atom'))


def l3c():
    drop('l3c_other_structure', CW, framing(CW, 'f_other_structure'))


def l3d():
    drop('l3d_same_type', CW, framing(CW, 'f_same_type'))


def l3e():
    drop('l3e_range_limit', 'forall_member_range_limit.c23', framing('forall_member_range_limit.c23', 'f_by_range'))


def l3f():
    drop('l3f_heap_loop', 'forall_member_heap_loop.c23', rows('forall_member_heap_loop.c23', 27, 'permission'))


CODE = 'forall_member_code_wrong.c23'


def l4a():
    drop('l4a_check_bound', CODE, rows(CODE, 45, 'out-of-bounds'))


def l4b():
    drop('l4b_check_flag', CODE, rows(CODE, 56, 'uninitialized'))


def l4c():
    drop('l4c_loop_bound', CODE, rows(CODE, 89, 'out-of-bounds'))


def l4d():
    source = 'forall_member_loop_unwritten_wrong.c23'
    n = next(i for i, l in enumerate((p3.O / 'drafts' / 'forall_member_loop_unwritten_wrong.c').read_text().split('\n')) if '<- unw' in l) + 1
    lines = rows(source, n, 'uninitialized')
    drop('l4d_loop_flag', source, lines)


def widen(name, source, cline, old, new):
    """limit 5: the interval over the array part of the application, one element wider, in the permission row of the line"""
    L = load(source)
    lines = [i for i in rows(source, cline, 'permission') if old in L[i]]
    assert lines, name
    for i in lines:
        head, _, tail = L[i].rpartition(old)
        L[i] = head + new + tail
    save(name, source, L, lines)


def l5a():
    widen('l5a_interval_wider', 'pure_member_contract_wrong.c23', 52, '+ 4))', '+ 5))')


QW = 'pure_member_quantified_wrong.c23'


def clause_rows(cline):
    L = load(QW)
    return [i for i in rows(QW, cline, 'precondition') if 'forall q0' in L[i]]


def l6a():
    drop('l6a_row_ensures', QW, clause_rows(43))


def l6b():
    drop('l6b_row_requires', QW, clause_rows(49))


def l6c():
    drop('l6c_row_kept', QW, [clause_rows(56)[-1]])


def l6d():
    L = load(QW)
    lines = [i for i in rows(QW, 69, 'precondition') if 'loc(member(v_t__0, 1), q0).v_int >= 0' in L[i]]
    assert lines
    for i in lines:
        L[i] = L[i].replace('loc(member(v_t__0, 1), q0).v_int >= 0', '0 >= 0')
    save('l6d_check_dummy', QW, L, lines)


def l1e():
    """a check and a loop over s.b read over s.a: trigger, slot reads, bound rows, in every place of the lines that name a binder"""
    source = 'forall_member_two_arrays_wrong.c23'
    L = load(source)
    lines = [i for i, l in enumerate(L) if 'q0' in l]
    changed = sub(L, lines, [('member(v_s__0, 1)', 'member(v_s__0, 0)')])
    assert changed
    save('l1e_code_member', source, L, changed)


CH = 'forall_member_chain_wrong.c23'


def chain_to_dummy(line, slot):
    """the read chain over `slot` (the outermost ternary whose first arm reads it) becomes the dummy"""
    while True:
        end = line.rfind('? ' + slot + '.v_int : 0)')
        if end < 0:
            return line
        depth, j = 0, end - 1
        while j >= 0:
            if line[j] == ')':
                depth += 1
            elif line[j] == '(':
                if depth == 0:
                    break
                depth -= 1
            j -= 1
        start = j
        # climb to the chain's outermost ternary: each level wraps `test ? read : (rest)`
        while True:
            depth, k = 0, start - 1
            while k >= 0:
                if line[k] == ')':
                    depth += 1
                elif line[k] == '(':
                    if depth == 0:
                        break
                    depth -= 1
                k -= 1
            if k < 0 or '? ' + slot + '.v_int : ' not in line[k:start]:
                break
            start = k
        depth, e = 0, start
        while True:
            if line[e] == '(':
                depth += 1
            elif line[e] == ')':
                depth -= 1
                if depth == 0:
                    break
            e += 1
        return line[:start] + '0' + line[e + 1:]


def p7(name, cline, category, slot, old=None, new=None):
    L = load(CH)
    lines = [i for i in rows(CH, cline, category) if 'forall q0' in L[i]]
    assert lines, name
    for i in lines:
        L[i] = L[i].replace(old, new) if old else chain_to_dummy(L[i], slot)
        assert slot + '.v_int' not in L[i].split('} ', 1)[1] or old, L[i]
    save(name, CH, L, lines)


def l7a():
    p7('l7a_check_dummy', 25, 'check', 'loc(member(v_s__0, 1), q0)', 'loc(member(v_s__0, 1), q0).v_int >= 0', '0 >= 0')


def l7b():
    p7('l7b_call_dummy', 45, 'precondition', 'loc(member(v_t__0, 1), q0)')


def l7c():
    p7('l7c_conv_dummy', 63, 'function-type', 'loc(member(loc(GB_gt__0(), 0), 1), q0)')


AL = 'forall_member_alias_wrong.c23'
OFF = 'offset_of(loc(member(p_t__0, 1), 0)) + 4)'


def l8a():
    """the member part's test in the framing row of the quantifier over the formal `p`: its upper bound gone"""
    L = load(AL)
    cond = ' && (offset_of(loc(block_of(p_p__1), q0)) < (' + OFF + ')'
    lines = [i for i in rows(AL, _line(AL, '<- wide'), 'permission') if cond in L[i]]
    assert lines
    for i in lines:
        L[i] = L[i].replace(cond, ' && true')
    save('l8a_part_wider', AL, L, lines)


def l8b():
    """the member part's test in the read chain of the ensures and of the return row narrowed to the first element"""
    L = load(AL)
    lines = [i for i, l in enumerate(L) if l.lstrip().startswith(('ensures', 'assert forall q0')) and 'block_of(p_p__1)' in l and '.v_int : 0)' in l and 'f_after' not in l]
    assert lines
    changed = []
    for i in lines:
        new = re.sub(r'(member\(p_t__0, 1\), 0\)\) \+ )4\)', r'\g<1>1)', L[i])
        if new != L[i]:
            L[i] = new
            changed.append(i)
    assert changed
    save('l8b_part_narrower', AL, L, changed)


def _line(source, mark):
    name = source.rsplit('.', 1)[0] + '.c'
    for d in ('drafts3', 'drafts'):
        f = p3.O / d / name
        if f.exists():
            return next(i for i, l in enumerate(f.read_text().split('\n')) if mark in l) + 1
    raise AssertionError(name)


def l9a():
    source = 'forall_member_app_loop_wrong.c23'
    L = load(source)
    lines = [i for i in rows(source, _line(source, '<- loop'), 'precondition') if 'forall q0' in L[i]]
    drop('l9a_app_obligation', source, lines)


PLANTS = {f.__name__: f for f in (l1a, l1b, l1c, l1d, l2a, l2b, l3a, l3b, l3c, l3d, l3e, l3f, l4a, l4b, l4c, l4d, l5a, l6a, l6b, l6c, l6d, l1e, l7a, l7b, l7c, l8a, l8b, l9a)}

if __name__ == '__main__':
    for name in (sys.argv[1:] or PLANTS):
        try:
            PLANTS[name]()
        except (AssertionError, StopIteration) as e:
            print(f'{name}: NOT PLANTED ({e!r})')
