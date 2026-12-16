#!/usr/bin/env python3
"""Spike S61 (a), the owned atom: upcase and its callers, and the offset twin."""
import sys
from lib import *
import gen_a
from gen_a import *

F = "schar"
lo, hi = CHAR[F]


def upcase_method(mut=None):
    """void upcase(char *s) requires owns_string(s) ensures owns_string(s)
       { size_t i = 0; while (s[i] != 0) { if ('a' <= s[i] && s[i] <= 'z') s[i] -= 32; ++i; } }"""
    cnt = f"({SL} + 1)"
    req = amount_rows([AMT]) + [wfn(P)] + string_atom(P, SL, F, AMT, True, True, owned=True)
    ens = string_atom(P, SL, F, AMT, True, False, owned=True)
    kl = "kl_p_s__0__0"
    body = ["var v_s__0: Ref", "var v_i__1: Int", f"var {kl}: Perm", "var t__0: Ref",
            f"v_s__0 := {P}", "v_i__1 := 0", f"{kl} := perm(lvloc(block_of({P})).lv)",
            "assert " + qr(P, cnt, f"acc({cell(P)}.v_{F})"),
            "assert " + qr(P, cnt, f"acc({cell(P)}.d_{F})"),
            "label lh_0", "while (true)"]
    inv = [
        f"invariant (0 <= v_i__1) && (v_i__1 <= {SIZE_MAX})",
        f"invariant ({P} != null) ==> acc(lvloc(block_of({P})).lv, {kl})",
        "invariant " + qr(P, cnt, f"acc({cell(P)}.v_{F})"),
        "invariant " + qr(P, cnt, f"acc({cell(P)}.d_{F})"),
        f"invariant forall k: Int :: {{ loc(block_of({P}), k) }} (((offset_of({P}) <= k) && (k < (offset_of({P}) + {cnt}))) && old[lh_0]({cell(P)}.d_{F})) ==> {cell(P)}.d_{F}",
        f"invariant forall k: Int :: {{ loc(block_of({P}), k) }} (((offset_of({P}) <= k) && (k < (offset_of({P}) + {cnt}))) && {cell(P)}.d_{F}) ==> (({lo_s(lo)} <= {cell(P)}.v_{F}) && ({cell(P)}.v_{F} <= {hi}))",
        # the user's invariant (C: i <= strlen(s) && forall k < i: s[k] != 0 && forall k in [i, strlen(s)]: s[k] == old(s[k]))
        f"invariant ((v_i__1 <= {SL}) ? 1 : 0) != 0",
        "invariant forall k: Int :: { loc(block_of(%s), k) } ((offset_of(%s) <= k) && (k < (offset_of(%s) + v_i__1))) ==> (%s.v_%s != 0)" % (P, P, P, cell(P), F),
        "invariant forall k: Int :: { loc(block_of(%s), k) } (((offset_of(%s) + v_i__1) <= k) && (k < (offset_of(%s) + %s))) ==> (%s.v_%s == old(%s.v_%s))" % (P, P, P, cnt, cell(P), F, cell(P), F),
        f"invariant (((v_i__1 <= {SL}) ? 1 : 0) != 0) ==> (!((({SL} - v_i__1) < 0) || ({SIZE_MAX} < ({SL} - v_i__1))))",
        f"decreases {SL} - v_i__1",
    ]
    body += indent(inv, 2)
    body.append("{")
    cellc = "loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1)"
    read_rows = [
        "assert v_s__0 != null",
        "assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)",
        "assert !(((offset_of(v_s__0) + v_i__1) < 0) || (len(block_of(v_s__0)) <= (offset_of(v_s__0) + v_i__1)))",
        f"assert perm({cellc}.v_{F}) > none",
        f"assert {cellc}.d_{F}",
    ]
    lb = list(read_rows)
    lb += [f"if (!((({cellc}.v_{F} != 0) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"]
    # the condition 'a' <= s[i] && s[i] <= 'z' reads twice
    lb += read_rows[:]
    lb += [f"if ((97 <= {cellc}.v_{F}) && ({cellc}.v_{F} <= 122)) {{"]
    newv = "0" if mut == "zero" else f"({cellc}.v_{F} - 32)"
    inner = list(read_rows)
    inner += [
        f"assert !(({newv} < {lo_s(lo)}) || ({hi} < {newv}))",
        f"t__0 := {cellc}",
        f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
        f"t__0.v_{F} := {newv}",
        f"t__0.d_{F} := true",
    ]
    lb += indent(inner, 2)
    lb += ["}",
           f"assert !(((v_i__1 + 1) < 0) || ({SIZE_MAX} < (v_i__1 + 1)))",
           "v_i__1 := v_i__1 + 1",
           f"assert ({P} != null) ==> (!(perm(lvloc(block_of({P})).lv) < {kl}))",
           "assert " + qr(P, cnt, f"acc({cell(P)}.v_{F})"),
           "assert " + qr(P, cnt, f"acc({cell(P)}.d_{F})")]
    body += indent(lb, 2)
    body.append("}")
    body.append("label l_brk__1")
    if mut == "term":
        # a moved terminator: store a non-zero over the terminator after the loop
        body += [
            f"assert !(((offset_of({P}) + {SL}) < 0) || (len(block_of({P})) <= (offset_of({P}) + {SL})))",
            f"assert !((120 < {lo_s(lo)}) || ({hi} < 120))",
            f"t__0 := loc(block_of({P}), offset_of({P}) + {SL})",
            f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
            f"t__0.v_{F} := 120",
            f"t__0.d_{F} := true",
        ]
    # return rows: the owned atom's ensures
    body += [
        "assert " + qr(P, cnt, f"acc({cell(P)}.v_{F})"),
        "assert " + qr(P, cnt, f"acc({cell(P)}.d_{F})"),
        f"assert ((({P} != null) && {wfn_inner(P)}) && (0 <= {cnt})) && ((offset_of({P}) + {cnt}) <= len(block_of({P})))",
        "assert " + qr(P, cnt, f"{cell(P)}.d_{F}"),
        "assert " + qr(P, cnt, f"(({lo_s(lo)} <= {cell(P)}.v_{F}) && ({cell(P)}.v_{F} <= {hi}))"),
        f"assert perm(lvloc(block_of({P})).lv) >= {AMT}",
        "assert " + string_value_rows(P, SL, F)[0],
        "assert " + string_value_rows(P, SL, F)[1],
    ]
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_upcase__5({P}: Ref, {SL}: Int, {AMT}: Perm)"
    out = ["// C/C++ function `upcase` (the owned string atom, question 583: the ensures restates both value rows for the same `sl_s__0`)"]
    out += fn_lines(sig, req, ens, "decreases", body)
    return out


def after_caller(mut=None):
    """size_t after(void) ensures r == 3 { char buf[4] = "abc"; upcase(buf); CERASTES_CHECK(buf[3] == 0); size_t n = strlen(buf); return n; }
       the caller learns the length from the owned atom's restated rows only"""
    fz = "str_fz"
    chars = [97, 98, 99, 0]
    decl = ["var v_buf__0: Ref", "var v_n__1: Int"] + [f"var t__{i}: Ref" for i in range(0, 4)] + [
        "var t__4: Ref", "var t__5: Int", "var t__6: Perm", "var t__7: Ref", "var t__8: Int", "var t__9: Perm", "var t__10: Int"]
    b = decl[:]
    b.append(f"v_buf__0 := alloc_arr_{F}(4)")
    for idx, v in enumerate(chars):
        b += store_const(f"t__{idx}", "v_buf__0", F, v, idx)
    b += [
        "assert !(((offset_of(v_buf__0) + 0) < 0) || (len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)))",
        "t__4 := loc(block_of(v_buf__0), offset_of(v_buf__0) + 0)",
        f"assert exists k: Int :: {{ loc(block_of(t__4), k) }} (offset_of(t__4) <= k) && (k < 4) && (loc(block_of(t__4), k).v_{F} == 0)",
        f"t__5 := {fz}(block_of(t__4), offset_of(t__4), 4) - offset_of(t__4)",
    ]
    b += call_rows_owned("t__4", "t__5", F, "t__6")
    b += ["f_upcase__5(t__4, t__5, t__6)"]
    # the caller learns the terminator and the length from the restated rows only
    b += [
        "assert !(((offset_of(v_buf__0) + 3) < 0) || (len(block_of(v_buf__0)) <= (offset_of(v_buf__0) + 3)))",
        f"assert perm(loc(block_of(v_buf__0), offset_of(v_buf__0) + 3).v_{F}) > none",
        f"assert loc(block_of(v_buf__0), offset_of(v_buf__0) + 3).d_{F}",
        f"assert ((loc(block_of(v_buf__0), offset_of(v_buf__0) + 3).v_{F} == 0) ? 1 : 0) != 0",
    ]
    # strlen of it again
    b += [
        "assert !(((offset_of(v_buf__0) + 0) < 0) || (len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)))",
        "t__7 := loc(block_of(v_buf__0), offset_of(v_buf__0) + 0)",
        f"assert exists k: Int :: {{ loc(block_of(t__7), k) }} (offset_of(t__7) <= k) && (k < 4) && (loc(block_of(t__7), k).v_{F} == 0)",
        f"t__8 := {fz}(block_of(t__7), offset_of(t__7), 4) - offset_of(t__7)",
    ]
    b += call_rows("t__7", "t__8", F, "t__9")
    b += ["t__10 := f_strlen__0(t__7, t__8, t__9)", "v_n__1 := t__10"]
    expect_n = 3 if mut != "wronglen" else 2
    b.append(f"assert ((v_n__1 == {expect_n}) ? 1 : 0) != 0")
    b.append("res := v_n__1")
    b += [
        f"assert forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).v_{F})",
        f"assert forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).d_{F})",
        "assert perm(lvloc(block_of(v_buf__0)).lv) == write",
        f"exhale forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).v_{F})",
        f"exhale forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).d_{F})",
        "exhale acc(lvloc(block_of(v_buf__0)).lv)",
        "assert ((res == 3) ? 1 : 0) != 0",
    ]
    if mut == "vacuity":
        b.append("assert false")
    b += ["goto l_end", "assert false", "label l_end"]
    sig = "method f_after__6() returns (res: Int)"
    return (["// C/C++ function `after` (a caller of the owned atom: what it learns about the characters is the restated rows)"]
            + fn_lines(sig, [], [f"(0 <= res) && (res <= {SIZE_MAX})", "((res == 3) ? 1 : 0) != 0"], "decreases", b))


H = gen_a.H
fixture = gen_a.fixture

if __name__ == "__main__":
    fixture("s61_a_upcase", F, [upcase_method()],
            H(["S61 (a) `upcase` over the owned string atom (record 0075 items 3 and 5, question 583): `owns_string(s)` in requires and ensures; the ensures restates `s[sl_s__0] == 0` and no `s[k]` below it is 0 for the same `sl_s__0`; the loop `while (s[i] != 0) { if ('a' <= s[i] && s[i] <= 'z') s[i] -= 32; ++i; }` with the user's two invariants (every cell below i is non-zero; every cell from i to sl equals its entry value, written `old(...)`), measure `sl - i`. Verifies."]))
    fixture("s61_a_upcase_vacuity_fail", F, [upcase_method("vacuity")],
            H(["S61 (a) vacuity twin of s61_a_upcase.vpr: `assert false` at the end of the body must fail."]))
    fixture("s61_a_upcase_zero_fail", F, [upcase_method("zero")],
            H(["S61 (a) twin of s61_a_upcase.vpr: the loop stores 0 over a lower-case letter: the invariant \"no cell below i is 0\" is not preserved."]))
    fixture("s61_a_upcase_term_fail", F, [upcase_method("term")],
            H(["S61 (a) twin of s61_a_upcase.vpr: after the loop the body stores 'x' over the terminator `s[sl]` (a moved terminator): the restated row `s[sl] == 0` of the ensures fails at the return."]))
    fixture("s61_a_upcase_caller", F, [strlen_method(F), upcase_method(), after_caller()],
            H(["S61 (a) a caller of the owned atom: `char buf[4] = \"abc\"; upcase(buf);` then the caller knows `buf[3] == 0` and `strlen(buf) == 3` from the restated rows alone (the ghost `str_fz(...) - off` is recomputed on the new heap and must equal the same length). Verifies."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_upcase_caller_wronglen_fail", F, [strlen_method(F), upcase_method(), after_caller("wronglen")],
            H(["S61 (a) twin of s61_a_upcase_caller.vpr: the caller claims strlen(buf) == 2 after upcase: its check fails."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_upcase_caller_vacuity_fail", F, [strlen_method(F), upcase_method(), after_caller("vacuity")],
            H(["S61 (a) vacuity twin of s61_a_upcase_caller.vpr: `assert false` at the end of `after` must fail."]),
            prelude_fz=True, allocs=True)
    # the offset twin with the one-past requires so that only the row `i <= sl` fails
    print("ok")
