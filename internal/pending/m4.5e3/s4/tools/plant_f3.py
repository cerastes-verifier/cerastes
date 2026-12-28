#!/usr/bin/env python3
"""plant_f3.py [name ...]: the plants of Commit 5's five limits.  Each reads vpr/<source>.vpr, writes plant/<name>.vpr (+ .map) and prints the changed lines.
A plant changes text only inside the named methods (or the ghost domain of a method), never a line count, unless it says it drops lines (map renumbered)."""
import pathlib, re, shutil, sys

O = pathlib.Path(__file__).resolve().parent


def load(name):
    return (O / 'vpr' / f'{name}.vpr').read_text().split('\n')


def methods(L, prefix):
    """line indices of every method span whose head starts `method <prefix>` (the method and its `__wf`)"""
    out = []
    for i, line in enumerate(L):
        if line.startswith('method ' + prefix + '__'):
            end = next(j for j in range(i + 1, len(L)) if L[j] == '}' or (j > i + 1 and L[j].startswith('// C/C++')))
            out.append(range(i, end + 1))
    assert out, prefix
    return [i for r in out for i in r]


def ghost_decls(L, prefix):
    return [i for i, line in enumerate(L) if re.match(r'\s+function hvq_' + prefix + r'__', line)]


def save(name, source, L, changed, note='', inserted=(), dropped=(), clone=()):
    """clone: (new 0-based line, the source line 0-based whose map rows it copies)"""
    # inserted: 0-based indices (in the final text) of lines the plant added; dropped: 0-based indices (in the source) of lines it removed (their map rows go)
    (O / 'plant').mkdir(exist_ok=True)
    (O / 'plant' / f'{name}.vpr').write_text('\n'.join(L))
    rows = []
    for row in (O / 'vpr' / f'{source}.vpr.map').read_text().split('\n'):
        if not row:
            continue
        f = row.split('\t')
        n = int(f[0]) - 1
        if n in dropped:
            continue
        n -= sum(1 for d in dropped if d < n)
        for i in sorted(inserted):
            if n >= i:
                n += 1
        f[0] = str(n + 1)
        rows.append('\t'.join(f))
    for new, src in clone:
        f = next(r for r in (O / 'vpr' / f'{source}.vpr.map').read_text().split('\n') if r.split('\t')[0] == str(src + 1)).split('\t')
        f[0] = str(new + 1)
        rows.append('\t'.join(f))
    (O / 'plant' / f'{name}.vpr.map').write_text('\n'.join(rows) + '\n')
    print(f'{name}: {len(changed)} lines {[i + 1 for i in changed]} {note}')


def sub(L, lines, pairs):
    changed = []
    for i in lines:
        new = L[i]
        for a, b in pairs:
            new = new.replace(a, b)
        if new != L[i]:
            L[i] = new
            changed.append(i)
    return changed


def swap_global(name, source, prefixes, old, new, old_gb, new_gb):
    """limit 1: the clause over `old` read as over `new`: its trigger, its slot reads and its ghost (the atoms' own block tests and the `acc` rows stay)"""
    L = load(source)
    lines = []
    for p in prefixes:
        lines += methods(L, p) + ghost_decls(L, p)
    pairs = [(f'loc({old}(), q0)', f'loc({new}(), q0)'), (f'__{old_gb}_', f'__{new_gb}_')]
    changed = sub(L, lines, pairs)
    save(name, source, L, changed)


def p1a():
    """other_global: the requires clause over g read as over h, with the tie of the source's own read h[0] that a lowering of the clause over h gives"""
    source = 'forall_global_contract_facts_wrong.c23'
    L = load(source)
    lines = methods(L, 'f_other_global') + ghost_decls(L, 'f_other_global')
    pairs = [('loc(GB_g__0(), q0)', 'loc(GB_h__1(), q0)'), ('__GB_g__0_', '__GB_h__1_')]
    changed = sub(L, lines, pairs)
    wf = next(i for i, l in enumerate(L) if l.startswith('method f_other_global__2__wf('))
    at = next(i for i in range(wf, len(L)) if L[i].lstrip().startswith('requires forall s: Int ::'))
    L.insert(at + 1, '  requires hvq_f_other_global__2__GB_h__1_pre(0) == hv_e0_pre')
    changed = [i + (i > at) for i in changed] + [at + 1]
    save('l1a_other_global', source, L, changed, inserted=[at + 1], clone=[(at + 1, at)])


def p1b():
    swap_global('l1b_other_global_ensures', 'forall_global_contract_facts_wrong.c23', ['f_other_global_ensures'], 'GB_h__1', 'GB_g__0', 'GB_h__1', 'GB_g__0')


def p1c():
    swap_global('l1c_other_global_call', 'forall_global_contract_facts_wrong.c23', ['f_needs_h', 'f_other_global_call'], 'GB_h__1', 'GB_g__0', 'GB_h__1', 'GB_g__0')


PLANTS = {f.__name__: f for f in (p1a, p1b, p1c)}


def drop(name, source, method):
    """limit 2: every framing row of `<method>__wf` dropped (map rows go too)"""
    L = load(source)
    wf = next(i for i, l in enumerate(L) if l.startswith(f'method {method}__') and '__wf(' in l)
    end = next(j for j in range(wf, len(L)) if L[j] == '}')
    rows = [i for i in range(wf, end) if L[i].lstrip().startswith('assert') and 'hvq_' in L[i]]
    assert rows, method
    N = [l for i, l in enumerate(L) if i not in rows]
    save(name, source, N, [], dropped=rows, note=f'dropped source lines {[i + 1 for i in rows]}')


def p2a():
    drop('l2_no_atom', 'forall_global_contract_wrong.c23', 'f_no_atom')


def p2b():
    drop('l2_past', 'forall_global_contract_wrong.c23', 'f_past')


def p2c():
    drop('l2_struct_no_atom', 'forall_global_contract_struct_wrong.c23', 'f_no_atom')


# the read chain over the global root `q0` (one atom): the array's own test, then the read, else the dummy
CHAIN = re.compile(r'\(\(\(\(block_of\(loc\((GB_\w+)\(\), q0\)\) == \1\(\)\) && \(0 <= offset_of\(loc\(\1\(\), q0\)\)\)\) && \(offset_of\(loc\(\1\(\), q0\)\) < \d+\)\) '
                   r'\? (old\(loc\(\1\(\), q0\)\.v_int\)|loc\(\1\(\), q0\)\.v_int) : 0\)')


def chains(name, source, to):
    """limit 3: in every call's and return's row (the `assert` lines of the bodies, not `__wf`) the chain becomes `to` (`dummy` or `bare`)"""
    L = load(source)
    wf = [i for i, l in enumerate(L) if '__wf(' in l and l.startswith('method')]
    first_wf = wf[0]
    changed, n = [], 0
    for i in range(first_wf):
        if L[i].lstrip().startswith('assert forall q0'):
            new, k = CHAIN.subn((lambda m: '0') if to == 'dummy' else (lambda m: m.group(2)), L[i])
            if k:
                L[i] = new
                changed.append(i)
                n += k
    save(name, source, L, changed, note=f'{n} chains')


def p3a():
    chains('l3_wrong_dummy', 'forall_global_contract_wrong.c23', 'dummy')


def p3b():
    chains('l3_wrong_bare', 'forall_global_contract_wrong.c23', 'bare')


PLANTS.update({f.__name__: f for f in (p2a, p2b, p2c, p3a, p3b)})



def p2d():
    """the requires' framing row of the leaf (the run at entry) dropped; the ensures' row keeps the ghosts in use"""
    source = 'forall_global_contract_struct_past_wrong.c23'
    L = load(source)
    wf = next(i for i, l in enumerate(L) if l.startswith('method f_past__') and '__wf(' in l)
    row = next(i for i in range(wf, len(L)) if L[i].lstrip().startswith('assert true ==> (forall q0'))
    N = [l for i, l in enumerate(L) if i != row]
    save('l2_struct_past', source, N, [], dropped=[row], note=f'dropped source line {row + 1}')


def p3c():
    chains('l3_call_dummy', 'forall_global_contract_chain_wrong.c23', 'dummy')


def p3d():
    chains('l3_call_bare', 'forall_global_contract_chain_wrong.c23', 'bare')


# limit 4: the disjunct over g's block in the framing row of the quantifier over the formal `p`
DISJUNCT = ('(((block_of(loc(block_of(p_p__0), q0)) == GB_g__0()) && (0 <= offset_of(loc(block_of(p_p__0), q0)))) && (offset_of(loc(block_of(p_p__0), q0)) < 4))')


def disjunct(name, to):
    source = 'forall_global_contract_formal_wrong.c23'
    L = load(source)
    # the framing rows only (the assert lines), never the requires' read chain
    rows = [i for i, l in enumerate(L) if DISJUNCT in l and l.lstrip().startswith('assert')]
    assert rows, 'no disjunct'
    for i in rows:
        L[i] = L[i].replace(DISJUNCT, to)
    save(name, source, L, rows)


def p4a():
    disjunct('l4_block_only', '(block_of(loc(block_of(p_p__0), q0)) == GB_g__0())')


def p4b():
    disjunct('l4_wider_bound', DISJUNCT.replace('< 4))', '< 5))'))


def p4c():
    disjunct('l4_bounds_only', '((0 <= offset_of(loc(block_of(p_p__0), q0))) && (offset_of(loc(block_of(p_p__0), q0)) < 4))')


def p4d():
    disjunct('l4_true', 'true')


# limit 5: the read with no binder `v[0].x` in `falling` (its place tests, then the read, else the dummy)
def free_read(name, to):
    source = 'forall_global_contract_struct_wrong.c23'
    L = load(source)
    idx = methods(L, 'f_falling')
    read = 'loc(member(loc(GB_v__0(), 0), 0), 0).v_int'
    changed, n = [], 0
    for i in idx:
        line = L[i]
        while True:
            end = line.find('? ' + read + ' : 0)')
            if end < 0:
                break
            # the condition: back from `?` to the parenthesis that opens the ternary
            depth, j = 0, end - 1
            while j >= 0:
                if line[j] == ')':
                    depth += 1
                elif line[j] == '(':
                    if depth == 0:
                        break
                    depth -= 1
                j -= 1
            stop = end + len('? ' + read + ' : 0)')
            new = {'dummy': '0', 'bare': read}[to]
            line = line[:j] + new + line[stop:]
            n += 1
        if line != L[i]:
            L[i] = line
            changed.append(i)
    assert n, 'no read'
    save(name, source, L, changed, note=f'{n} reads')


def p5a():
    free_read('l5_free_dummy', 'dummy')


def p5b():
    free_read('l5_free_bare', 'bare')


PLANTS.update({f.__name__: f for f in (p2d, p3c, p3d, p4a, p4b, p4c, p4d, p5a, p5b)})


# limit 3 at a function-pointer conversion: the rows are  lines of the converting functions, no Viper call stands behind them
def p3e():
    chains('l3_conv_dummy', 'forall_global_contract_conv_wrong.c23', 'dummy')


def p3f():
    chains('l3_conv_bare', 'forall_global_contract_conv_wrong.c23', 'bare')


PLANTS.update({f.__name__: f for f in (p3e, p3f)})

if __name__ == '__main__':
    for name in (sys.argv[1:] or PLANTS):
        PLANTS[name]()
