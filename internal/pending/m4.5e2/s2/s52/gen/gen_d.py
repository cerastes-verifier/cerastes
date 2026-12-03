# S52 row (d) builder: the as-built text of the C program build/m4.5e2/s52/c2/inc_noold.c (emitted: c2/inc_noold.vpr) with
# `old(...)` written into its two quantified loop invariants and its ensures, and the OLDFRAME line added (spike script; its
# output is the fixtures; not run again once they are in the tree).  usage (worktree root): python3 build/m4.5e2/s52/gen/gen_d.py
import re, os, sys
OUT = 'build/m4.5e2/s52/ddir'
os.makedirs(OUT, exist_ok=True)
S = open('build/m4.5e2/s52/c2/inc_noold.vpr').read()

def bal(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == '(':
            d += 1
        elif t[j] == ')':
            d -= 1
            if d == 0:
                return j + 1
    raise ValueError

def atom(t, start_tag, which):
    """the first atom `(<start_tag>R)` whose R mentions `which`; returns (atom text, R)"""
    for m in re.finditer(re.escape(start_tag), t):
        a = t[m.start():bal(t, m.start())]
        if which in a:
            return a, a[len(start_tag):-1]
    raise KeyError(start_tag + which)

# the wf method and the Hvq domain are cut: the body method needs neither
cut = S.index('// cerastes:domain-ok 0061')
T = S[:cut].rstrip() + '\n'

a1v, Rv = atom(T, '(1 <= ', 'block_of(v_a__0)')
a1p, Rp = atom(T, '(1 <= ', 'block_of(p_a__0), q0)) == block_of(p_a__0)) && (offset_of(p_a__0)')
assert Rv != Rp
T = T.replace(a1v, f'({Rv} == old({Rv}) + 1)')
T = T.replace(f'({Rv} <= 100)', 'true')
T = T.replace(a1p, f'({Rp} == old({Rp}) + 1)')
T = T.replace(f'({Rp} <= 100)', 'true')
a0v, _ = atom(T, '(0 <= ', Rv)
assert a0v == f'(0 <= {Rv})', a0v
T = T.replace(a0v, f'({Rv} == old({Rv}))')
T = T.replace(f'({Rv} < 100)', 'true')

FRAMEV = '(((block_of(loc(block_of(v_a__0), q0)) == block_of(p_a__0)) && (offset_of(p_a__0) <= offset_of(loc(block_of(v_a__0), q0)))) && (offset_of(loc(block_of(v_a__0), q0)) < (offset_of(p_a__0) + p_n__1)))'
assert FRAMEV in T
OLDFRAME = ('    invariant forall q0: Int :: { loc(block_of(v_a__0), q0) } ((((-2147483648) <= (q0 - offset_of(v_a__0))) && ((q0 - offset_of(v_a__0)) <= 2147483647)) && '
            '((0 <= (q0 - offset_of(v_a__0))) && ((q0 - offset_of(v_a__0)) < v_n__1))) ==> ' + FRAMEV)
lines = T.split('\n')
k = next(i for i, l in enumerate(lines) if l.startswith('    invariant') and 'forall q0' in l and 'v_a__0' in l)
lines.insert(k, OLDFRAME + '  // OLDFRAME')
T = '\n'.join(lines)
assert 'old(' in T

def fixture(name, expects, comment, text, rows=None):
    L = text.split('\n')
    body = ['// ' + c for c in comment]
    body.append('// (built from the emitted Viper of `build/cerastes verify` on build/m4.5e2/s52/c2/inc_noold.c, c2/inc_noold.vpr: the same text with `old(...)` written into the two quantified invariants and the ensures, and the OLDFRAME line added by hand (record 0061 item 12; S45 (g)); the `__wf` method and the `Hvq_` domain of the emitted file are left out (the body method needs neither); not checked by lint_viper.py; no `define`; no inhale or assume)')
    body += L
    nh = len(expects)
    rowlines = [i + 1 + nh for i, l in enumerate(body) if l.rstrip().endswith('// ROW')]
    hdr = []
    for e in expects:
        if e == 'verified':
            hdr.append('// expect: verified')
        else:
            kind, n = e
            hdr.append(f'// expect: error {kind} @ L{rowlines[n]}')
    assert 'verified' in expects or len(rowlines) == len(expects), (name, len(rowlines), len(expects))
    open(os.path.join(OUT, name), 'w').write('\n'.join(hdr + body) + '\n')

fixture('s52_d_inc_all.vpr', ['verified'], [
    "S52 (d), record 0065 item 14 (record 0061 item 12): the tutorial's `inc_all` (plan section 15) on as-built text: requires owns_range(a, n) && forall(small, a, n); ensures owns_range && forall(added_one, a, n) with added_one(k) = a[k] == old(a[k]) + 1; the loop carries two quantified invariants, `forall(added_one, a, i)` (every element below i is its entry value plus one) and `forall(unchanged_from, a, n, i)` (from i on it is its entry value), written with Viper's unlabeled old(...) (the method's entry state) inside the quantifier, the OLDFRAME line (every slot of [0, n) is inside the range the requires owns, so the entry value is read under permission) and the FRAME lines the emitted file already has; the overflow row of a[i] + 1 rests on the second invariant and the requires' `small` (old values below 100). The text without `old` is verified by the tool today (c2/inc_noold.c, `verified`)."],
    T)


def mark(text, pred, nth=0):
    L = text.split('\n')
    idx = [i for i, l in enumerate(L) if pred(l)]
    assert idx, 'no line to mark'
    L[idx[nth]] += '  // ROW'
    return '\n'.join(L)

# off-by-one twin: the first invariant's forall runs to i + 1
Tt = T.replace('((q0 - offset_of(v_a__0)) < v_i__2)', '((q0 - offset_of(v_a__0)) < (v_i__2 + 1))')
assert Tt != T
Tn = Tt.replace('  requires ((p_n__1 >= 0) ? 1 : 0) != 0\n', '  requires ((p_n__1 >= 0) ? 1 : 0) != 0\n  requires 1 <= p_n__1\n')
assert Tn != Tt
Tn = mark(Tn, lambda l: l.startswith('    invariant forall q0') and '(v_i__2 + 1)' in l and 'old(' in l)
fixture('s52_d_inc_all_offbyone_fail.vpr', [('invariant-entry:assertion.false', 0)], [
    "S52 (d) twin: the first invariant's forall names i + 1 elements (`forall(added_one, a, i + 1)`) and the requires states n >= 1 (so the frame of the slot i holds): at loop entry (i == 0) the invariant claims a[0] == old(a[0]) + 1, which is false: exactly one error, Silicon's loop-entry check of the user's invariant"],
    Tn)
Tf = mark(Tt, lambda l: l.startswith('  assert') and '(v_i__2 + 1)' in l, 0)
Tf = mark(Tf, lambda l: l.startswith('    invariant forall q0') and '(v_i__2 + 1)' in l and 'old(' in l)
fixture('s52_d_inc_all_offbyone_frame_fail.vpr', [('assert:assertion.false', 0), ('invariant-entry:assertion.false', 1)], [
    "S52 (d) twin, the same off-by-one WITHOUT the n >= 1 room: two errors, the frame row of the first invariant before the loop (the entry asserts that slot i is inside the owned range: `i + 1 <= n` is not known when n may be 0) and Silicon's loop-entry check of the user's invariant"],
    Tf)

# vacuity: assert false after the counter step in the body and before the end of the method
Tv = T.replace('    v_i__2 := v_i__2 + 1\n', '    v_i__2 := v_i__2 + 1\n    assert false  // ROW\n').replace('  label l_end', '  assert false  // ROW\n  label l_end')
fixture('s52_d_inc_all_vacuity_fail.vpr', [('assert:assertion.false', 0), ('assert:assertion.false', 1)], [
    "S52 (d) VACUITY twin of s52_d_inc_all.vpr: `assert false` after the counter step inside the loop body and after the loop: each must be reported (two errors); an unreachable or inconsistent path would hide one"],
    Tv)

# the OLDFRAME twin: the second invariant reads the entry value of one slot more than the requires owns (`forall(unchanged_from, a, n + 1, i)`)
# clause 2's guard is `(v_i <= q0 - off) && (q0 - off < v_n)`; OLDFRAME's range `< v_n` follows it
G2 = '((q0 - offset_of(v_a__0)) < v_n__1)'
To = T.replace(G2, '((q0 - offset_of(v_a__0)) < (v_n__1 + 1))')
assert To != T
To0 = To
# FRAME rows of the second clause (the asserts before the loop that name n + 1) are left out, so the OLDFRAME line is the only row that can report the unowned slot
pre = To.split('  label lh_0')[0]
post = '  label lh_0' + To.split('  label lh_0', 1)[1]
pre = '\n'.join(l for l in pre.split('\n') if not (l.startswith('  assert') and '(v_n__1 + 1)' in l))
Tx = pre + '\n' + post
Tx = mark(Tx, lambda l: l.endswith('// OLDFRAME'))
fixture('s52_d_oldframe_fail.vpr', [('invariant-entry:assertion.false', 0)], [
    "S52 (d) twin of the OLDFRAME line: the second invariant names n + 1 elements (`forall(unchanged_from, a, n + 1, i)`), so it reads the entry value of the slot n, which the requires does not own; the FRAME asserts before the loop that name n + 1 are left out of this file (a model of a lowering that wrote OLDFRAME and no FRAME row for the entry read), so the OLDFRAME line is the row that reports it: exactly one error, at Silicon's loop-entry check. With the FRAME rows present (the as-built text) the FRAME row reports it first and Silicon stops that path: one error at the assert, none at OLDFRAME (scratch: build/m4.5e2/s52/dscratch/); with OLDFRAME dropped and FRAME present, the same one error"],
    Tx)
# scratch (not a fixture): the same without the OLDFRAME line
Td = '\n'.join(l for l in To0.split('\n') if not l.endswith('// OLDFRAME'))
os.makedirs('build/m4.5e2/s52/dscratch', exist_ok=True)
open('build/m4.5e2/s52/dscratch/s52_d_oldframe_dropped.vpr', 'w').write('// expect: verified\n' + Td + '\n')
