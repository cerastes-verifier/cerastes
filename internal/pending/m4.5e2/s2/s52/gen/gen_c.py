# S52 row (c) builder (spike script; its output is the fixtures; not run again once they are in the tree).
# usage: python3 build/m4.5e2/s52/gen/gen_c.py   (from the worktree root; writes build/m4.5e2/s52/cdir/*.vpr)
import os, sys
sys.path.insert(0, 'build/m4.5e2/s52/gen')
from lib import PRELUDE, WFP, INT, Q

OUT = 'build/m4.5e2/s52/cdir'
os.makedirs(OUT, exist_ok=True)

K = 'loc(block_of(v_q), k)'
def LQ(M, body):   # a quantifier over the written atom's range [q, q + M)
    return f"forall k: Int :: {{ {K} }} ((offset_of(v_q) <= k) && (k < (offset_of(v_q) + {M}))) ==> {body}"

def requires_owns(room=0, live=True, reads=False, extra=()):
    P, N = 'p_p', 'p_n'
    A = 'amt_0' if reads else None
    kp = f"loc(block_of({P}), k)"
    def QP(body): return f"forall k: Int :: {{ {kp} }} ((offset_of({P}) <= k) && (k < (offset_of({P}) + {N}))) ==> {body}"
    r = [INT(N), "(none < amt_0) && (amt_0 < write)", WFP(P), f"{P} != null", WFP(P), f"0 <= {N}",
         f"(offset_of({P}) + {N}) <= len(block_of({P}))" if room == 0 else f"((offset_of({P}) + {N}) + {room}) <= len(block_of({P}))"]
    amt = ", amt_0" if reads else ""
    r += [QP(f"acc({kp}.v_int{amt})"), QP(f"acc({kp}.d_int{amt})"), QP(f"{kp}.d_int"),
          QP(f"(((-2147483648) <= {kp}.v_int) && ({kp}.v_int <= 2147483647))")]
    if live: r.append("acc(lvloc(block_of(p_p)).lv, amt_0)")
    r += list(extra)
    return r

def rows(M, mark_acc=None, back=False, live_row=True, reads=False):
    """the atom's entry rows (back=False) or back-edge rows (back=True) for the range [q, q + M); mark_acc: the acc-v row gets '// ROW' (the failing row of a twin)"""
    ind = '    ' if back else '  '
    L = []
    shape = f"(v_q != null) && ({WFP('v_q')}) && (0 <= {M}) && ((offset_of(v_q) + {M}) <= len(block_of(v_q)))"
    L.append(f"{ind}assert {shape}")
    am = 'aw_v' ; ad = 'aw_d'
    L.append(f"{ind}assert " + LQ(M, f"acc({K}.v_int, aw_v)") + ("  // ROW" if mark_acc == 'v' else ""))
    L.append(f"{ind}assert " + LQ(M, f"acc({K}.d_int, aw_d)") + ("  // ROW" if mark_acc == 'd' else ""))
    L.append(f"{ind}assert (({M}) > 0) ==> ((aw_v > none) && (aw_d > none))")
    L.append(f"{ind}assert " + LQ(M, f"{K}.d_int"))
    L.append(f"{ind}assert " + LQ(M, f"(((-2147483648) <= {K}.v_int) && ({K}.v_int <= 2147483647))"))
    if live_row:
        L.append(f"{ind}assert perm(lvloc(block_of(v_q)).lv) >= aw_l")
        L.append(f"{ind}assert aw_l > none" + ("  // ROW" if mark_acc == 'live' else ""))
    return L

def invariants(M, reads=False, stepped=True, user=True):
    I = ["    invariant ((-2147483648) <= v_i) && (v_i <= 2147483647)",
         "    invariant (0 <= v_i) && (v_i <= v_n)"]
    if user:
        I.append("    invariant v_q == loc(block_of(v_p), offset_of(v_p) + v_i)" if stepped else "    invariant v_q == v_p")
    I.append(f"    invariant (v_q != null) && ({WFP('v_q')}) && (0 <= {M}) && ((offset_of(v_q) + {M}) <= len(block_of(v_q)))")
    I.append(f"    invariant (({M}) > 0) ==> ((aw_v > none) && (aw_d > none))")
    I.append("    invariant " + LQ(M, f"acc({K}.v_int, aw_v)"))
    I.append("    invariant " + LQ(M, f"acc({K}.d_int, aw_d)"))
    I.append("    invariant " + LQ(M, f"{K}.d_int"))
    I.append("    invariant " + LQ(M, f"(((-2147483648) <= {K}.v_int) && ({K}.v_int <= 2147483647))"))
    if reads:
        I.append("    invariant (aw_v < write) ==> (" + LQ(M, f"({K}.v_int == old[lh_0]({K}.v_int))") + ")")
    I.append("    invariant aw_l > none")
    I.append("    invariant acc(lvloc(block_of(v_q)).lv, aw_l)")
    return I

HEAD_VARS = ["  var v_e: Ref", "  var v_p: Ref", "  var v_n: Int", "  var v_q: Ref", "  var v_i: Int", "  var t: Int",
             "  var w: Ref", "  var aw_v: Perm", "  var aw_d: Perm", "  var aw_l: Perm"]
INIT = ["  v_p := p_p", "  v_n := p_n", "  v_q := v_p", "  v_i := 0",
        "  aw_v := perm(loc(block_of(v_q), offset_of(v_q)).v_int)",
        "  aw_d := perm(loc(block_of(v_q), offset_of(v_q)).d_int)",
        "  aw_l := perm(lvloc(block_of(v_q)).lv)"]

def STEP(n=1, bad=False):
    return [f"    assert (v_q != null) ==> (perm(lvloc(block_of(v_q)).lv) > none)",
            f"    assert !(((offset_of(v_q) + {n}) < 0) || (len(block_of(v_q)) < (offset_of(v_q) + {n})))",
            f"    v_q := loc(block_of(v_q), offset_of(v_q) + {n})"]
INCI = ["    assert !(((v_i + 1) < (-2147483648)) || (2147483647 < (v_i + 1)))", "    v_i := v_i + 1"]

def method(name, requires, body, ensures=("p_p != null",)):
    out = [f"method {name}(p_p: Ref, p_n: Int, amt_0: Perm)"]
    out += ["  requires " + r for r in requires]
    out += ["  ensures " + e for e in ensures]
    out += ["  decreases", "{"] + HEAD_VARS + body + ["}"]
    return out

VAC = "assert false  // ROW"

def walk(name='f_walk', M='(v_n - v_i)', requires=None, entry_mark=None, back_mark=None, step=1, user=True,
         after=(), vac=False, loop=True, label=False, tail_after_loop=(), body_vac=True):
    requires = requires if requires is not None else requires_owns()
    B = list(INIT)
    B += rows(M, mark_acc=entry_mark)
    B += ["  label lh_0"] if label else []
    B += ["  while (v_i < v_n)"] + invariants(M, user=user) + ["    decreases v_n - v_i", "  {"]
    B += ["    assert v_q != null",
          "    assert !((perm(v_q.v_int) != write) || (perm(v_q.d_int) != write))",
          "    v_q.v_int := 0", "    v_q.d_int := true"]
    B += STEP(step) + INCI
    if vac and body_vac: B += ["    " + VAC]
    B += rows(M, mark_acc=back_mark, back=True)
    B += ["  }"]
    B += list(tail_after_loop)
    if vac: B += ["  " + VAC]
    return method(name, requires, B)

def fixed(name='f_fixed', vac=False):
    M = 'v_n'
    B = list(INIT) + rows(M)
    B += ["  while (v_i < v_n)"] + invariants(M, stepped=False) + ["    decreases v_n - v_i", "  {"]
    B += ["    assert v_q != null",
          "    assert (v_q != null) ==> (perm(lvloc(block_of(v_q)).lv) > none)",
          "    assert !((offset_of(v_q) + v_i) < 0 || (len(block_of(v_q)) <= (offset_of(v_q) + v_i)))",
          "    w := loc(block_of(v_q), offset_of(v_q) + v_i)",
          "    assert !((perm(w.v_int) != write) || (perm(w.d_int) != write))",
          "    w.v_int := v_i", "    w.d_int := true"] + INCI
    if vac: B += ["    " + VAC]
    B += rows(M, back=True) + ["  }"]
    B += ["  assert v_q == v_p"]
    if vac: B += ["  " + VAC]
    return method(name, requires_owns(), B)


def walk_end(name='f_walk_end', vac=False):
    # the stepped base with the count a pointer difference: owns_range(q, e - q), e = p + n, the loop `while (q != e)`
    M = '(offset_of(v_e) - offset_of(v_q))'
    B = ["  v_p := p_p", "  v_n := p_n", "  v_q := v_p", "  v_e := loc(block_of(v_p), offset_of(v_p) + v_n)",
         "  aw_v := perm(loc(block_of(v_q), offset_of(v_q)).v_int)",
         "  aw_d := perm(loc(block_of(v_q), offset_of(v_q)).d_int)",
         "  aw_l := perm(lvloc(block_of(v_q)).lv)"]
    B += rows(M)
    I = ["    invariant (block_of(v_q) == block_of(v_e)) && (offset_of(v_q) <= offset_of(v_e))",
         "    invariant v_e == loc(block_of(v_p), offset_of(v_p) + v_n)"] + invariants(M, user=False)[2:]
    B += ["  while (v_q != v_e)"] + I + ["    decreases offset_of(v_e) - offset_of(v_q)", "  {"]
    B += ["    assert v_q != null",
          "    assert !((perm(v_q.v_int) != write) || (perm(v_q.d_int) != write))",
          "    v_q.v_int := 0", "    v_q.d_int := true"]
    B += STEP(1)
    if vac: B += ["    " + VAC]
    B += rows(M, back=True) + ["  }"]
    B += ["  assert v_q == v_e"]
    if vac: B += ["  " + VAC]
    return method(name, requires_owns(), B)

def reads_walk(name='f_reads', write=False, vac=False):
    M = '(v_n - v_i)'
    req = requires_owns(reads=True)
    B = list(INIT) + rows(M, reads=True)
    B += ["  label lh_0", "  while (v_i < v_n)"] + invariants(M, reads=True) + ["    decreases v_n - v_i", "  {"]
    B += ["    assert v_q != null",
          "    assert (perm(v_q.v_int) > none) && (perm(v_q.d_int) > none) && v_q.d_int",
          "    t := v_q.v_int",
          "    assert v_q.v_int == old[lh_0](v_q.v_int)"]
    if write:
        B += ["    assert !((perm(v_q.v_int) != write) || (perm(v_q.d_int) != write))  // ROW",
              "    v_q.v_int := t", "    v_q.d_int := true"]
    B += STEP(1) + INCI
    if vac: B += ["    " + VAC]
    B += rows(M, back=True, reads=True) + ["  }"]
    if vac: B += ["  " + VAC]
    return method(name, req, B)

def double(name='f_double'):
    # WRONG lowering (a model of what the written atom must NOT do): the loop carries the formal's range place (the emitted
    # conjuncts of range_loop_fill) AND the written atom over the same slots
    M = 'v_n'
    kp = "loc(block_of(p_p), k)"
    def QP(body): return f"forall k: Int :: {{ {kp} }} ((offset_of(p_p) <= k) && (k < (offset_of(p_p) + p_n))) ==> {body}"
    B = list(INIT) + rows(M)
    B += ["  while (v_i < v_n)"]
    B += ["    invariant " + QP("acc(loc(block_of(p_p), k).v_int)"), "    invariant " + QP("acc(loc(block_of(p_p), k).d_int)")]
    inv = invariants(M, stepped=False)
    j = next(i for i, l in enumerate(inv) if 'acc(loc(block_of(v_q), k).v_int, aw_v)' in l)
    inv[j] += "  // ROW"
    B += inv + ["    decreases v_n - v_i", "  {", "    v_i := v_i + 1", "  }"]
    return method(name, requires_owns(), B)

def write_fixture(path, expects, comment, methods):
    body = ["// " + c for c in comment]
    body.append("// (hand-written spike fixture of record 0065 (S52 (c)), modelled on the emitted Viper of `build/cerastes verify` on a C program (build/m4.5e2/s52/c2/{fill,walk}.vpr) and on S48 (k)'s written atom (tests/viper-smoke/memory/s48_k_written_atom.vpr); not checked by lint_viper.py; no `define`; no inhale or assume)")
    body += PRELUDE
    for m in methods:
        body.append("")
        body += m
    nh = len(expects)
    rowlines = [i + 1 + nh for i, l in enumerate(body) if l.rstrip().endswith('// ROW')]
    hdr = []
    for e in expects:
        if e == 'verified':
            hdr.append("// expect: verified")
        else:
            kind, n = e
            hdr.append(f"// expect: error {kind} @ L{rowlines[n]}")
    assert 'verified' in expects or len(rowlines) == len(expects), (path, len(rowlines), len(expects))
    open(os.path.join(OUT, path), 'w').write("\n".join(hdr + body) + "\n")

NOLIVE = requires_owns(live=False)

# ---- the fixtures
write_fixture('s52_c_written_range.vpr', ['verified'], [
    "S52 (c), record 0065 item 14: a written range atom in a loop invariant, the WArr shape of S48 (k) (record 0064 item 15) with a variable count: owns_range(q, m) on a pointer LOCAL q: the quantified permissions, flags and type range over [q, q + m) under the amounts taken from the first slot at loop entry (aw_v, aw_d), the liveness fraction aw_l, the entry rows and the back-edge rows before each closing; `(m > 0) ==> amounts > none` (an empty range holds only the liveness). Five methods. f_walk: q stepped each iteration, count n - i, the user's `q == p + i`. f_walk_end: q stepped, the count a pointer difference `e - q` with e = p + n (the loop `while (q != e)`, the ordering `q <= e` stated as one block and ordered offsets). f_fixed: q := p never moved, count n. f_empty: the same loop as f_walk with n == 0 (an empty range at entry and exit: no slot is held, `perm(q[0]) == none`, the liveness fraction is held). f_reads: reads_range(q, n - i) (the amounts are the formal's amt_0, values kept under write by old[lh_0]), read-only body.",
    "The function CONSUMES the range (its ensures names no range: a partnerless requires), and the loop carries no place for the formal's range: the written atom is the only carrier of these slots. How it coexists with an automatic range place over the same block (NOTAUTO) is not tested here except by the wrong-lowering twin s52_c_double_fail."],
    [walk('f_walk'), fixed('f_fixed'), walk_end('f_walk_end'),
     walk('f_empty', requires=requires_owns(extra=["p_n == 0"]),
          tail_after_loop=["  assert perm(loc(block_of(v_q), offset_of(v_q)).v_int) == none",
                           "  assert perm(lvloc(block_of(v_q)).lv) >= aw_l",
                           "  assert perm(lvloc(block_of(v_q)).lv) > none"]),
     reads_walk('f_reads')])

write_fixture('s52_c_written_range_entry_fail.vpr', [('assert:insufficient.permission', 0)], [
    "S52 (c) twin: the invariant claims one slot more than the function owns at entry (count n - i + 1, with room stated so that the shape row holds): the entry row of the permissions fails, a marked row of the atom, not Silicon's own invariant check"],
    [walk('f_walk', M='((v_n - v_i) + 1)', requires=requires_owns(room=1), entry_mark='v', user=False)])

write_fixture('s52_c_written_range_back_fail.vpr', [('assert:insufficient.permission', 0)], [
    "S52 (c) twin: the base is stepped each iteration but the count does NOT shrink (the invariant says owns_range(q, n)): at the back edge the atom claims the slot one past the range the iteration started with; room is stated (offset_of(p) + 2n <= len) so the shape row holds, the user's `q == p + i` stays true, and the back-edge row of the permissions fails, a marked row, not Silicon's own invariant check"],
    [walk('f_walk', M='v_n', requires=requires_owns(extra=["((offset_of(p_p) + p_n) + p_n) <= len(block_of(p_p))"]), back_mark='v')])

write_fixture('s52_c_written_range_empty_write_fail.vpr', [('assert:assertion.false', 0)], [
    "S52 (c) twin: after the loop over an empty range (n == 0) the function writes q[0]: the empty atom held the liveness fraction only, so the write's permission row fails"],
    [walk('f_empty', requires=requires_owns(extra=["p_n == 0"]),
          tail_after_loop=["  assert !((perm(v_q.v_int) != write) || (perm(v_q.d_int) != write))  // ROW"])])

write_fixture('s52_c_written_range_no_live_fail.vpr', [('assert:assertion.false', 0)], [
    "S52 (c) twin: the requires holds no liveness fraction (no acc(lvloc(..).lv, amt_0)): the entry row `aw_l > none` fails (the atom's liveness amount, a marked row)"],
    [walk('f_walk', requires=NOLIVE, entry_mark='live')])

write_fixture('s52_c_written_range_reads_write_fail.vpr', [('assert:assertion.false', 0)], [
    "S52 (c) twin: the body of the reads_range walk writes through q (a fraction below write): the write's permission row fails, not an invariant row"],
    [reads_walk('f_reads', write=True)])

write_fixture('s52_c_written_range_double_fail.vpr', [('invariant-entry:insufficient.permission', 0)], [
    "S52 (c), a WRONG lowering: the loop carries the formal's range place (the emitted conjuncts of range_loop_fill) AND the written atom over the same slots (q := p, count n), with no NOTAUTO guard: the invariant holds the permissions twice and Silicon's own entry check fails. The failure is at Silicon's own check, not a marked row: it is the reason the written atom's conjuncts need the disjointness test (record 0064 item 15's NOTAUTO) against an automatic range place of the same block."],
    [double()])

write_fixture('s52_c_written_range_vacuity_fail.vpr', [('assert:assertion.false', i) for i in range(9)], [
    "S52 (c) VACUITY twin of s52_c_written_range.vpr: `assert false` is inserted inside each loop body that is reachable (after the counter step, before the back-edge rows) and at the end of each of the five methods: each must be reported (one error each, 9 in all: f_empty's body is dead by its requires n == 0 and carries none); an unreachable or inconsistent path would hide one"],
    [walk('f_walk', vac=True), fixed('f_fixed', vac=True), walk_end('f_walk_end', vac=True),
     walk('f_empty', requires=requires_owns(extra=["p_n == 0"]), vac=True, body_vac=False,
          tail_after_loop=["  assert perm(loc(block_of(v_q), offset_of(v_q)).v_int) == none",
                           "  assert perm(lvloc(block_of(v_q)).lv) >= aw_l",
                           "  assert perm(lvloc(block_of(v_q)).lv) > none"]),
     reads_walk('f_reads', vac=True)])
