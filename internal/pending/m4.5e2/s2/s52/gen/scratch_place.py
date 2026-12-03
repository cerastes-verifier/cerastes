# SCRATCH (not fixtures): the written range atom BESIDE the formal's automatic range place (the configuration of a parameter copy), stepped base, count n - i
import os
src = open('build/m4.5e2/s52/gen/gen_c.py').read().split('# ---- the fixtures')[0]
exec(src)
OUT = 'build/m4.5e2/s52/cplace'
os.makedirs(OUT, exist_ok=True)
HEAD_VARS.append("  var kl: Perm")
NA = "(block_of(v_q) != block_of(p_p))"
kp = "loc(block_of(p_p), k)"
def QP(body): return f"forall k: Int :: {{ {kp} }} ((offset_of(p_p) <= k) && (k < (offset_of(p_p) + p_n))) ==> {body}"

def inv_place(M):
    I = ["    invariant ((-2147483648) <= v_i) && (v_i <= 2147483647)",
         "    invariant (0 <= v_i) && (v_i <= v_n)",
         "    invariant v_q == loc(block_of(v_p), offset_of(v_p) + v_i)",
         "    invariant (p_p != null) ==> acc(lvloc(block_of(p_p)).lv, kl)",
         "    invariant " + QP("acc(loc(block_of(p_p), k).v_int)"),
         "    invariant " + QP("acc(loc(block_of(p_p), k).d_int)"),
         "    invariant " + f"forall k: Int :: {{ {kp} }} (((offset_of(p_p) <= k) && (k < (offset_of(p_p) + p_n))) && old[lh_0]({kp}.d_int)) ==> {kp}.d_int",
         "    invariant " + f"forall k: Int :: {{ {kp} }} (((offset_of(p_p) <= k) && (k < (offset_of(p_p) + p_n))) && {kp}.d_int) ==> (((-2147483648) <= {kp}.v_int) && ({kp}.v_int <= 2147483647))",
         f"    invariant (v_q != null) && ({WFP('v_q')}) && (0 <= {M}) && ((offset_of(v_q) + {M}) <= len(block_of(v_q)))"]
    body = invariants(M, user=False)
    # body = [int, i-range, shape, amounts, accv, accd, flags, range, aw_l>none, acc lv]
    for l in body[3:]:
        e = l.strip()[len('invariant '):]
        I.append(f"    invariant {NA} ==> ({e})")
    return I

def place_method(name, M='(v_n - v_i)', requires=None, entry_mark=None, vac=False):
    requires = requires if requires is not None else requires_owns()
    B = list(INIT) + ["  kl := perm(lvloc(block_of(p_p)).lv)"] + rows(M, mark_acc=entry_mark)
    B += ["  label lh_0", "  while (v_i < v_n)"] + inv_place(M) + ["    decreases v_n - v_i", "  {"]
    B += ["    assert v_q != null",
          "    assert !((perm(v_q.v_int) != write) || (perm(v_q.d_int) != write))",
          "    v_q.v_int := 0", "    v_q.d_int := true"] + STEP(1) + INCI
    if vac: B += ["    " + VAC]
    B += ["    assert (p_p != null) ==> (!(perm(lvloc(block_of(p_p)).lv) < kl))",
          "    assert " + QP("acc(loc(block_of(p_p), k).v_int)"), "    assert " + QP("acc(loc(block_of(p_p), k).d_int)")]
    B += rows(M, back=True) + ["  }"]
    B += ["  assert " + QP("acc(loc(block_of(p_p), k).v_int)"), "  assert " + QP("acc(loc(block_of(p_p), k).d_int)")]
    if vac: B += ["  " + VAC]
    ens = [r for r in requires_owns()[3:]]
    return method(name, requires, B, ensures=ens)

write_fixture('c_place_stepped.vpr', ['verified'], ["SCRATCH: formal's range place + the written atom (conjuncts under NOTAUTO = block_of(q) != block_of(p), shape row unguarded), stepped base, count n - i, body writes *q, entry and back-edge rows, the whole range returned by the ensures"], [place_method('f_walk_place')])
write_fixture('c_place_stepped_count_fail.vpr', [('assert:insufficient.permission', 0)], ["SCRATCH twin: count n - i + 1, room stated: the entry row of the permissions fails even though NOTAUTO drops the conjuncts (the row still checks containment)"], [place_method('f_walk_place', M='((v_n - v_i) + 1)', requires=requires_owns(room=1), entry_mark='v')])
write_fixture('c_place_stepped_vacuity_fail.vpr', [('assert:assertion.false', 0), ('assert:assertion.false', 1)], ["SCRATCH vacuity: assert false in the body and after the loop"], [place_method('f_walk_place', vac=True)])
