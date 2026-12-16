#!/usr/bin/env python3
"""Spike S61 (a): the string atoms in emitted form.  Writes fixtures/s61_a_*.vpr (expect line patched by finalize.py)."""
import os
import sys
from lib import *

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "fixtures")
os.makedirs(OUT, exist_ok=True)

P = "p_s__0"
SL = "sl_s__0"
AMT = "amt_0"


def wf_method(name, formals, rows):
    out = [f"// well-formedness of the contract of C/C++ function `{name}`",
           f"method f_{name}__wf({formals})"]
    out += [f"  requires {r}" for r in rows[0]]
    out.append("  decreases")
    out.append("{")
    out += [f"  {a}" for a in rows[1]]
    out.append("}")
    return out


def loop_frame_read(p, cnt, F, amt, kl):
    lo, hi = CHAR[F]
    return [
        f"invariant (0 <= v_i__1) && (v_i__1 <= {SIZE_MAX})",
        f"invariant ({p} != null) ==> acc(lvloc(block_of({p})).lv, {kl})",
        "invariant " + qr(p, cnt, f"acc({cell(p)}.v_{F}, {amt})"),
        "invariant " + qr(p, cnt, f"acc({cell(p)}.d_{F}, {amt})"),
        "invariant " + qr(p, cnt, f"old[lh_0]({cell(p)}.d_{F})", ).replace("==> old[lh_0]", "==> old[lh_0]") if False else
        "invariant " + f"forall k: Int :: {{ loc(block_of({p}), k) }} (((offset_of({p}) <= k) && (k < (offset_of({p}) + {cnt}))) && old[lh_0]({cell(p)}.d_{F})) ==> {cell(p)}.d_{F}",
        "invariant " + f"forall k: Int :: {{ loc(block_of({p}), k) }} (((offset_of({p}) <= k) && (k < (offset_of({p}) + {cnt}))) && {cell(p)}.d_{F}) ==> (({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))",
        "invariant " + qr(p, cnt, f"({cell(p)}.v_{F} == old[lh_0]({cell(p)}.v_{F}))"),
    ]


def ret_rows_read(p, cnt, F, amt):
    """the explicit rows at a return of a function holding a read atom on p (the emitted tail)"""
    lo, hi = CHAR[F]
    return [
        "assert " + qr(p, cnt, f"acc({cell(p)}.v_{F}, {amt})"),
        "assert " + qr(p, cnt, f"acc({cell(p)}.d_{F}, {amt})"),
        f"assert ((({p} != null) && {wfn_inner(p)}) && (0 <= {cnt})) && ((offset_of({p}) + {cnt}) <= len(block_of({p})))",
        "assert " + qr(p, cnt, f"{cell(p)}.d_{F}"),
        "assert " + qr(p, cnt, f"(({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))"),
        f"assert perm(lvloc(block_of({p})).lv) >= {amt}",
    ]


def strlen_method(F, mut=None):
    """size_t strlen(const char *s) requires string(s) ensures string(s) && r == strlen(s) { size_t i = 0; while (s[i] != 0) ++i; return i; }"""
    cnt = f"({SL} + 1)"
    lo, hi = CHAR[F]
    req = amount_rows([AMT]) + [wfn(P)] + string_atom(P, SL, F, AMT, True, True)
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})"] + string_atom(P, SL, F, AMT, False, False)
    res_row = f"res == {SL}"
    if mut == "wronglen":
        res_row = f"res == ({SL} + 1)"
    ens.append(f"(({res_row.replace('res == ', 'res == ')}) ? 1 : 0) != 0".replace("((res", "((res"))
    kl = "kl_p_s__0__0"
    body = [
        f"var v_s__0: Ref",
        f"var v_i__1: Int",
        f"var {kl}: Perm",
        f"v_s__0 := {P}",
        "v_i__1 := 0",
        f"{kl} := perm(lvloc(block_of({P})).lv)",
        "assert " + qr(P, cnt, f"acc({cell(P)}.v_{F}, {AMT})"),
        "assert " + qr(P, cnt, f"acc({cell(P)}.d_{F}, {AMT})"),
        "label lh_0",
        "while (true)",
    ]
    inv = loop_frame_read(P, cnt, F, AMT, kl)
    inv.append(f"invariant ((v_i__1 <= {SL}) ? 1 : 0) != 0")
    inv.append(f"invariant (((v_i__1 <= {SL}) ? 1 : 0) != 0) ==> (!((({SL} - v_i__1) < 0) || ({SIZE_MAX} < ({SL} - v_i__1))))")
    inv.append(f"decreases {SL} - v_i__1")
    body += indent(inv, 2)
    body.append("{")
    loop_body = [
        "assert v_s__0 != null",
        "assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)",
        "assert !(((offset_of(v_s__0) + v_i__1) < 0) || (len(block_of(v_s__0)) <= (offset_of(v_s__0) + v_i__1)))",
        f"assert perm(loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1).v_{F}) > none",
        f"assert loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1).d_{F}",
        f"if (!(((loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1).v_{F} != 0) ? 1 : 0) != 0)) {{",
        "  goto l_brk__1",
        "}",
        f"assert !(((v_i__1 + 1) < 0) || ({SIZE_MAX} < (v_i__1 + 1)))",
        "v_i__1 := v_i__1 + 1",
        f"assert ({P} != null) ==> (!(perm(lvloc(block_of({P})).lv) < {kl}))",
        "assert " + qr(P, cnt, f"acc({cell(P)}.v_{F}, {AMT})"),
        "assert " + qr(P, cnt, f"acc({cell(P)}.d_{F}, {AMT})"),
    ]
    body += indent(loop_body, 2)
    body.append("}")
    body += ["label l_brk__1", "res := v_i__1"]
    body += ret_rows_read(P, cnt, F, AMT)
    body.append(f"assert ((res == {SL}) ? 1 : 0) != 0" if mut != "wronglen" else f"assert ((res == ({SL} + 1)) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_strlen__0({P}: Ref, {SL}: Int, {AMT}: Perm) returns (res: Int)"
    out = ["// C/C++ function `strlen` (a string parameter: one ghost formal `sl_s__0`, record 0075 item 5)"]
    out += fn_lines(sig, req, ens, "decreases", body)
    return out


def caller_header(name, F, with_string=True, extra_req=()):
    pass


def pass_through(F, mut=None):
    """size_t h(const char *s) requires string(s) ensures string(s) && r == strlen(s) { return strlen(s); }   (item 6 (ii))"""
    cnt = f"({SL} + 1)"
    req = amount_rows([AMT]) + [wfn(P)] + string_atom(P, SL, F, AMT, True, True)
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})"] + string_atom(P, SL, F, AMT, False, False)
    ens.append(f"((res == {SL}) ? 1 : 0) != 0")
    body = ["var v_s__0: Ref", "var t__0: Ref", "var t__1: Int", "var t__2: Perm", "var t__3: Int",
            f"v_s__0 := {P}", "t__0 := v_s__0", f"t__1 := {SL}"]
    body += call_rows("t__0", "t__1", F, "t__2")
    body += ["t__3 := f_strlen__0(t__0, t__1, t__2)", "res := t__3"]
    body += ret_rows_read(P, cnt, F, AMT)
    body.append(f"assert ((res == {SL}) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_pass__1({P}: Ref, {SL}: Int, {AMT}: Perm) returns (res: Int)"
    return ["// C/C++ function `pass` (item 6 (ii): the ghost argument is the caller's own `sl_s__0`)"] + fn_lines(sig, req, ens, "decreases", body)


def offset_call(F, mut=None):
    """size_t tail(const char *s, size_t i) requires string(s) && i <= strlen(s) ensures string(s) && r == strlen(s) - i { return strlen(s + i); }  (item 6 (ii), offset)"""
    cnt = f"({SL} + 1)"
    PI = "p_i__2"
    req = [f"(0 <= {PI}) && ({PI} <= {SIZE_MAX})"] + amount_rows([AMT]) + [wfn(P)] + [f"((({PI} <= {SL}) ? 1 : 0) != 0)"] if False else None
    req = [f"(0 <= {PI}) && ({PI} <= {SIZE_MAX})"] + amount_rows([AMT]) + [wfn(P)]
    sa = string_atom(P, SL, F, AMT, True, True)
    if mut != "noreq":
        req += [f"((({PI} <= {SL}) ? 1 : 0) != 0)"]
    else:
        req += [f"(({PI} <= ({SL} + 1)) ? 1 : 0) != 0"]
    req += sa
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})"] + string_atom(P, SL, F, AMT, False, False)
    ens.append(f"((res == ({SL} - {PI})) ? 1 : 0) != 0")
    body = ["var v_s__0: Ref", "var v_i__1: Int", "var t__0: Ref", "var t__1: Int", "var t__2: Perm", "var t__3: Int",
            f"v_s__0 := {P}", f"v_i__1 := {PI}",
            "assert !(((offset_of(v_s__0) + v_i__1) < 0) || (len(block_of(v_s__0)) < (offset_of(v_s__0) + v_i__1)))",
            "t__0 := loc(block_of(v_s__0), offset_of(v_s__0) + v_i__1)",
            f"assert (0 <= v_i__1) && (v_i__1 <= {SL})",
            f"t__1 := {SL} - v_i__1"]
    body += call_rows("t__0", "t__1", F, "t__2")
    body += ["t__3 := f_strlen__0(t__0, t__1, t__2)", "res := t__3"]
    body += ret_rows_read(P, cnt, F, AMT)
    body.append(f"assert !((({SL} - {PI}) < 0) || ({SIZE_MAX} < ({SL} - {PI})))")
    body.append(f"assert ((res == ({SL} - {PI})) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_tail__2({P}: Ref, {SL}: Int, {PI}: Int, {AMT}: Perm) returns (res: Int)"
    out = ["// C/C++ function `tail` (item 6 (ii) at an offset: the ghost argument is `sl_s__0 - i` under the row `0 <= i && i <= sl_s__0`)"]
    out += fn_lines(sig, req, ens, "decreases", body)
    out.append("")
    out += wf_method("tail", f"{P}: Ref, {SL}: Int, {PI}: Int, {AMT}: Perm, res: Int",
                     ([f"(none < {AMT}) && ({AMT} < write)", wfn(P), f"(0 <= {PI}) && ({PI} <= {SIZE_MAX})", f"(0 <= res) && (res <= {SIZE_MAX})", bound_row(SL)],
                      [f"assert ((({PI} <= {SL}) ? 1 : 0) != 0) ==> (!((({SL} - {PI}) < 0) || ({SIZE_MAX} < ({SL} - {PI}))))"]))
    return out


def local_array(F, mut=None):
    """size_t local(void) ensures r == 3 { char buf[4] = "abc"; size_t n = strlen(buf); buf[0] = 'x'; return n; }   (item 6 (iii), a named local array)"""
    lo, hi = CHAR[F]
    fz = "str_fz" if F == "schar" else "str_fz_uchar"
    chars = [97, 98, 99, 0]
    if mut == "noterm":
        chars = [97, 98, 99, 100]
    body = ["var v_buf__0: Ref", "var v_n__1: Int"] + [f"var t__{i}: Ref" if i < 5 else None for i in range(0)]
    decl = ["var v_buf__0: Ref", "var v_n__1: Int", "var t__0: Ref", "var t__1: Ref", "var t__2: Ref", "var t__3: Ref",
            "var t__4: Ref", "var t__5: Int", "var t__6: Perm", "var t__7: Int", "var t__8: Ref"]
    b = decl[:]
    b.append(f"v_buf__0 := alloc_arr_{F}(4)")
    for idx, v in enumerate(chars):
        b += store_const(f"t__{idx}", "v_buf__0", F, v, idx)
    b += [
        "assert !(((offset_of(v_buf__0) + 0) < 0) || (len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)))",
        "t__4 := loc(block_of(v_buf__0), offset_of(v_buf__0) + 0)",
        f"assert exists k: Int :: {{ loc(block_of(t__4), k) }} (offset_of(t__4) <= k) && (k < 4) && (loc(block_of(t__4), k).v_{F} == 0)",
        (f"t__5 := {fz}(block_of(t__4), offset_of(t__4), 4) - offset_of(t__4)" if mut != "ghost2" else "t__5 := 2"),
    ]
    b += call_rows("t__4", "t__5", F, "t__6")
    b += ["t__7 := f_strlen__0(t__4, t__5, t__6)", "v_n__1 := t__7"]
    expect_n = 3 if mut != "wronglen" else 4
    b.append(f"assert ((v_n__1 == {expect_n}) ? 1 : 0) != 0")
    b += store_const("t__8", "v_buf__0", F, 120, 0)
    b.append("res := v_n__1")
    b += [
        f"assert forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).v_{F})",
        f"assert forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).d_{F})",
        "assert perm(lvloc(block_of(v_buf__0)).lv) == write",
        f"exhale forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).v_{F})",
        f"exhale forall k: Int :: {{ loc(block_of(v_buf__0), k) }} ((0 <= k) && (k < 4)) ==> acc(loc(block_of(v_buf__0), k).d_{F})",
        "exhale acc(lvloc(block_of(v_buf__0)).lv)",
    ]
    b.append("assert ((res == 3) ? 1 : 0) != 0" if mut != "wronglen" else "assert ((res == 4) ? 1 : 0) != 0")
    if mut == "vacuity":
        b.append("assert false")
    b += ["goto l_end", "assert false", "label l_end"]
    sig = "method f_local__3() returns (res: Int)"
    return (["// C/C++ function `local` (item 6 (iii): a named local array; `str_fz` over its cells, the row \"some element is 0\" at the call)"]
            + fn_lines(sig, [], [f"(0 <= res) && (res <= {SIZE_MAX})", "((res == 3) ? 1 : 0) != 0"], "decreases", b))


def range_param(F, mut=None):
    """size_t rp(const char *buf, size_t m) requires reads_range(buf, m) && m >= 2 && buf[m-1] == 0 ensures reads_range(buf, m) && r + 1 < m { return strlen(buf + 1); }
    (item 6 (iii): a range parameter of the caller's contract, at an offset)"""
    lo, hi = CHAR[F]
    fz = "str_fz" if F == "schar" else "str_fz_uchar"
    PB, PM = "p_buf__0", "p_m__1"
    req = [f"(0 <= {PM}) && ({PM} <= {SIZE_MAX})"] + amount_rows([AMT]) + [wfn(PB)]
    req += range_rows_pure(PB, PM) + range_rows_perm(PB, PM, F, AMT)
    guard = (f"(((block_of(loc(block_of({PB}), offset_of({PB}) + ({PM} - 1))) == block_of({PB})) && (offset_of({PB}) <= offset_of(loc(block_of({PB}), offset_of({PB}) + ({PM} - 1))))) && "
             f"(offset_of(loc(block_of({PB}), offset_of({PB}) + ({PM} - 1))) < (offset_of({PB}) + {PM}))) ? loc(block_of({PB}), offset_of({PB}) + ({PM} - 1)).v_{F} : 0")
    m_ge = "2" if mut != "m1" else "1"
    req += [f"(({PM} >= {m_ge}) ? 1 : 0) != 0", f"({guard}) == 0"]
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})"] + range_rows_pure(PB, PM) + range_rows_perm(PB, PM, F, AMT)
    ens.append(f"(((res + 1) < {PM}) ? 1 : 0) != 0")
    b = ["var v_buf__0: Ref", "var v_m__1: Int", "var t__0: Ref", "var t__1: Int", "var t__2: Perm", "var t__3: Int",
         f"v_buf__0 := {PB}", f"v_m__1 := {PM}",
         "assert !(((offset_of(v_buf__0) + 1) < 0) || (len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 1)))",
         "t__0 := loc(block_of(v_buf__0), offset_of(v_buf__0) + 1)",
         f"assert exists k: Int :: {{ loc(block_of(t__0), k) }} (offset_of(t__0) <= k) && (k < (offset_of({PB}) + {PM})) && (loc(block_of(t__0), k).v_{F} == 0)",
         f"t__1 := {fz}(block_of(t__0), offset_of(t__0), offset_of({PB}) + {PM}) - offset_of(t__0)"]
    b += call_rows("t__0", "t__1", F, "t__2")
    b += ["t__3 := f_strlen__0(t__0, t__1, t__2)", "res := t__3"]
    b += ret_rows_read(PB, PM, F, AMT)
    b.append(f"assert (((res + 1) < {PM}) ? 1 : 0) != 0")
    if mut == "vacuity":
        b.append("assert false")
    b += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_rp__4({PB}: Ref, {PM}: Int, {AMT}: Perm) returns (res: Int)"
    return ["// C/C++ function `rp` (item 6 (iii): a range parameter of the caller's contract, with an offset)"] + fn_lines(sig, req, ens, "decreases", b)


def fixture(name, F, methods, header_extra, prelude_fz=False, allocs=False, expect="verified"):
    lines = [f"// expect: {expect}"]
    lines += header_extra
    lines.append("")
    lines.append("// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit")
    lines.append("")
    fs = [F]
    lines += fields(fs)
    lines.append("")
    lines += block_dom()
    lines.append("")
    if allocs:
        lines += alloc_arr(F)
        lines.append("")
    if prelude_fz:
        lines += str_fz(F, "str_fz" if F == "schar" else "str_fz_uchar")
        lines.append("")
    for m in methods:
        lines += m
        lines.append("")
    path = os.path.join(OUT, name + ".vpr")
    with open(path, "w") as f:
        f.write("\n".join(lines).rstrip("\n") + "\n")
    return path


H = lambda txt: [f"// {l}" for l in txt]

if __name__ == "__main__":
    which = sys.argv[1:] or ["all"]
    # (a1) strlen callee alone
    fixture("s61_a_strlen", "schar", [strlen_method("schar")],
            H(["S61 (a) the string atom's rows (record 0075 item 5, the bound row in place of the spike's block-length requires): `strlen` in index form over `const char *s` (plain char shares signed char's cell: v_schar/d_schar), ghost formal `sl_s__0`, loop invariant `i <= sl` and measure `sl - i`, `ensures res == sl`. Verifies.",
               "Hand-emitted in the OLD binary's range-atom style (build/m4.6/s1/s61/gen_a.py); not produced by the encoder and not checked by lint_viper.py."]))
    fixture("s61_a_strlen_vacuity_fail", "schar", [strlen_method("schar", "vacuity")],
            H(["S61 (a) vacuity twin of s61_a_strlen.vpr: `assert false` at the end of the body must fail."]))
    fixture("s61_a_strlen_wronglen_fail", "schar", [strlen_method("schar", "wronglen")],
            H(["S61 (a) twin of s61_a_strlen.vpr: the body claims `res == sl + 1` (a wrong length): the return row fails."]))
    fixture("s61_a_strlen_uchar", "uchar", [strlen_method("uchar")],
            H(["S61 (a) `strlen` over `const unsigned char *s`: the same rows over v_uchar/d_uchar, type range 0 .. 255. Verifies."]))
    # (a2) callers
    ms = [strlen_method("schar"), pass_through("schar"), offset_call("schar"), local_array("schar"), range_param("schar")]
    fixture("s61_a_callers", "schar", ms,
            H(["S61 (a) callers of item 6: (ii) pass-through `h(s) { return strlen(s); }` (ghost argument `sl_s__0`), (ii) at an offset `tail(s, i) { return strlen(s + i); }` (ghost `sl_s__0 - i` under the row `0 <= i && i <= sl_s__0`), (iii) a named local array `char buf[4] = \"abc\"` (ghost `str_fz(...) - off`, the row \"some element is 0\" at the call; the caller then still writes buf[0]), (iii) a range parameter at an offset `rp(buf, m) requires reads_range(buf, m) && m >= 2 && buf[m-1] == 0 { return strlen(buf + 1); }`. Verifies."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_callers_uchar", "uchar", [strlen_method("uchar"), pass_through("uchar"), local_array("uchar")],
            H(["S61 (a) the unsigned char callers: pass-through and a named local `unsigned char buf[4] = \"abc\"` with `str_fz_uchar` (the first-zero function over v_uchar). Verifies."]),
            prelude_fz=True, allocs=True)
    # twins of the callers
    fixture("s61_a_caller_noterm_fail", "schar", [strlen_method("schar"), local_array("schar", "noterm")],
            H(["S61 (a) twin of the local-array caller: buf = {'a','b','c','d'} holds no terminator, so the row \"some element of buf[0 .. 4) is 0\" fails (record 0075 item 6 (iii): category out-of-bounds, \"the buffer passed as a string is not shown to hold a terminator\")."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_caller_wronglen_fail", "schar", [strlen_method("schar"), local_array("schar", "wronglen")],
            H(["S61 (a) twin of the local-array caller: the caller claims the length of \"abc\" is 4: its check fails."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_caller_wrongghost_fail", "schar", [strlen_method("schar"), local_array("schar", "ghost2")],
            H(["S61 (a) twin of the local-array caller: the ghost argument is forced to 2 (a length that is not the first zero of \"abc\"): the row `buf[2] == 0` at the call fails (the callee's terminator row; the rows catch a wrong ghost whoever supplies it)."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_caller_vacuity_fail", "schar", [strlen_method("schar"), local_array("schar", "vacuity"), pass_through("schar", "vacuity"), offset_call("schar", "vacuity"), range_param("schar", "vacuity")],
            H(["S61 (a) vacuity twin of s61_a_callers.vpr: `assert false` at the end of each caller body (four of them) must fail."]),
            prelude_fz=True, allocs=True)
    fixture("s61_a_caller_offset_past_fail", "schar", [strlen_method("schar"), offset_call("schar", "noreq")],
            H(["S61 (a) twin of `tail`: with the weaker requires `i <= strlen(s) + 1` (so s + i is still inside the block), the row `0 <= i && i <= sl` at the call of strlen(s + i) fails (an offset past the length)."]))
    fixture("s61_a_caller_range_m1_fail", "schar", [strlen_method("schar"), range_param("schar", "m1")],
            H(["S61 (a) twin of `rp`: with `m >= 1` instead of `m >= 2`, buf + 1 may be at or past the end of the range: the row \"some element of buf[1 .. m) is 0\" fails."]),
            prelude_fz=True, allocs=False)
    print("ok")
