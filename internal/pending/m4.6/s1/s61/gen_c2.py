#!/usr/bin/env python3
"""Spike S61 (c): the six bodies (index form over plain char) and callers.  See gen_c.py for the conventions."""
import sys
from lib import *
import gen_a
from gen_a import H
import gen_c
from gen_c import *

SZ = f"(0 <= {{v}}) && ({{v}} <= {SIZE_MAX})"


def loop_head(label_n=0):
    return ["label lh_0"]


def mk_memcpy(mut=None):
    """void *memcpy(void *dest, const void *src, size_t n) -- as `char *` (item 12)"""
    D, S, N = "p_dest__0", "p_src__1", "p_n__2"
    dd = Atom(D, "v_dest__0", N, "w", "amt_0", "kl_p_dest__0__0", must_init=True)
    ss = Atom(S, "v_src__1", N, "r", "amt_1", "kl_p_src__1__0")
    req = [f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows(["amt_0", "amt_1"]) + [wfn(D), wfn(S)] + dd.req_rows() + ss.rows()
    # the dest atom's ensures: initialized
    dd_ens = Atom(D, "v_dest__0", N, "w", "amt_0", "kl_p_dest__0__0")
    ens = dd_ens.rows() + ss.rows() + [same_row(D, S, N), f"((res == {D}) ? 1 : 0) != 0"]
    inv = ["invariant (0 <= v_i__3) && (v_i__3 <= %s)" % SIZE_MAX] + dd.frame_inv(None) + ss.frame_inv(dd) + [
        f"invariant ((v_i__3 <= v_n__2) ? 1 : 0) != 0",
        "invariant " + qr(D, "v_i__3", f"{cell(D)}.d_{F}") + "",
        "invariant " + same_row(D, S, "v_i__3"),
        f"invariant (((v_i__3 <= v_n__2) ? 1 : 0) != 0) ==> (!(((v_n__2 - v_i__3) < 0) || ({SIZE_MAX} < (v_n__2 - v_i__3))))",
        "decreases v_n__2 - v_i__3",
    ]
    cellS = "loc(block_of(v_src__1), offset_of(v_src__1) + v_i__3)"
    body = ["var v_dest__0: Ref", "var v_src__1: Ref", "var v_n__2: Int", "var v_i__3: Int",
            "var kl_p_dest__0__0: Perm", "var kl_p_src__1__0: Perm", "var t__0: Ref",
            f"v_dest__0 := {D}", f"v_src__1 := {S}", f"v_n__2 := {N}",
            f"if (lvloc(block_of({D})) == lvloc(block_of({S}))) {{ }}",
            "v_i__3 := 0",
            f"if (lvloc(block_of({S})) == lvloc(block_of({D}))) {{ }}",
            dd.keep_init(), ss.keep_init()]
    body += dd.entry_asserts() + ss.entry_asserts()
    body += ["label lh_0", "while (((v_i__3 < v_n__2) ? 1 : 0) != 0)"]
    body += indent(inv, 2)
    body.append("{")
    lb = read_rows("v_src__1", "v_i__3")[:2] + ["assert v_dest__0 != null", "assert (v_dest__0 != null) ==> (perm(lvloc(block_of(v_dest__0)).lv) > none)",
          "assert !(((offset_of(v_dest__0) + v_i__3) < 0) || (len(block_of(v_dest__0)) <= (offset_of(v_dest__0) + v_i__3)))"] + read_rows("v_src__1", "v_i__3")[2:]
    store_val = cellS + f".v_{F}" if mut != "zero" else "0"
    lb += ["t__0 := loc(block_of(v_dest__0), offset_of(v_dest__0) + v_i__3)",
           f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
           f"t__0.v_{F} := {store_val}", f"t__0.d_{F} := true",
           f"assert !(((v_i__3 + 1) < 0) || ({SIZE_MAX} < (v_i__3 + 1)))", "v_i__3 := v_i__3 + 1"]
    lb += dd.back_edge(None) + ss.back_edge(dd)
    body += indent(lb, 2)
    body.append("}")
    body.append(f"res := v_dest__0")
    body += dd_ens.ret_rows(ss) + ss.ret_rows(dd)
    body.append("assert " + same_row(D, S, N))
    body.append(f"assert ((res == {D}) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_memcpy__2({D}: Ref, {S}: Ref, {N}: Int, amt_0: Perm, amt_1: Perm) returns (res: Ref)"
    return ["// C/C++ function `memcpy` (item 14: owns_range(dest, n) with must_init, reads_range(src, n); the void * parameters read as plain char, item 12)"] + fn_lines(sig, req, ens, "decreases", body)


def mk_memset(mut=None):
    S, C, N = "p_s__0", "p_c__1", "p_n__2"
    ss = Atom(S, "v_s__0", N, "w", "amt_0", "kl_p_s__0__0", must_init=True)
    ss_ens = Atom(S, "v_s__0", N, "w", "amt_0", "kl_p_s__0__0")
    cexp = f"(({C} > 127) ? ({C} - 256) : {C})"
    isrow = is_row(S, cexp, N)
    req = [f"((-2147483648) <= {C}) && ({C} <= 2147483647)", f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows(["amt_0"]) + [wfn(S)] + [
        f"((((-128) <= {C}) && ({C} <= 255)) ? 1 : 0) != 0"][: (1 if mut != "norange" else 0)] + ss.req_rows()
    ens = ss_ens.rows() + [isrow, f"((res == {S}) ? 1 : 0) != 0"]
    inv = [f"invariant (0 <= v_i__5) && (v_i__5 <= {SIZE_MAX})"] + ss.frame_inv(None) + [
        "invariant ((v_i__5 <= v_n__2) ? 1 : 0) != 0",
        "invariant " + qr(S, "v_i__5", f"{cell(S)}.d_{F}") + "",
        "invariant " + is_row(S, "v_value__4", "v_i__5"),
        f"invariant (((v_i__5 <= v_n__2) ? 1 : 0) != 0) ==> (!(((v_n__2 - v_i__5) < 0) || ({SIZE_MAX} < (v_n__2 - v_i__5))))",
        "decreases v_n__2 - v_i__5"]
    body = ["var v_s__0: Ref", "var v_c__1: Int", "var v_n__2: Int", "var v_byte__3: Int", "var v_value__4: Int", "var v_i__5: Int",
            "var kl_p_s__0__0: Perm", "var t__0: Ref",
            f"v_s__0 := {S}", f"v_c__1 := {C}", f"v_n__2 := {N}",
            "assert 256 != 0", "assert !((v_c__1 == (-2147483648)) && (256 == (-1)))",
            "v_byte__3 := c_rem(v_c__1, 256)",
            "if (((v_byte__3 < 0) ? 1 : 0) != 0) {",
            "  assert !(((v_byte__3 + 256) < (-2147483648)) || (2147483647 < (v_byte__3 + 256)))",
            "  v_byte__3 := v_byte__3 + 256",
            "}",
            "if (((v_byte__3 > 127) ? 1 : 0) != 0) {",
            "  assert !(((v_byte__3 - 256) < (-2147483648)) || (2147483647 < (v_byte__3 - 256)))",
            "  v_byte__3 := v_byte__3 - 256",
            "}",
            f"assert !((v_byte__3 < (-128)) || (127 < v_byte__3))",
            "v_value__4 := v_byte__3",
            "v_i__5 := 0", ss.keep_init()]
    body += ss.entry_asserts()
    body += ["label lh_0", "while (((v_i__5 < v_n__2) ? 1 : 0) != 0)"]
    body += indent(inv, 2)
    body.append("{")
    nv = "v_value__4" if mut != "off" else "0"
    lb = ["assert v_s__0 != null", "assert (v_s__0 != null) ==> (perm(lvloc(block_of(v_s__0)).lv) > none)",
          "assert !(((offset_of(v_s__0) + v_i__5) < 0) || (len(block_of(v_s__0)) <= (offset_of(v_s__0) + v_i__5)))",
          f"assert !((v_value__4 < (-128)) || (127 < v_value__4))",
          "t__0 := loc(block_of(v_s__0), offset_of(v_s__0) + v_i__5)",
          f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
          f"t__0.v_{F} := {nv}", f"t__0.d_{F} := true",
          f"assert !(((v_i__5 + 1) < 0) || ({SIZE_MAX} < (v_i__5 + 1)))", "v_i__5 := v_i__5 + 1"]
    lb += ss.back_edge(None)
    body += indent(lb, 2)
    body.append("}")
    body.append("res := v_s__0")
    body += ss_ens.ret_rows(None)
    body.append("assert " + isrow)
    body.append(f"assert ((res == {S}) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_memset__3({S}: Ref, {C}: Int, {N}: Int, amt_0: Perm) returns (res: Ref)"
    return ["// C/C++ function `memset` (item 14: c in -128 .. 255; the byte as plain char is c - 256 when c >= 128)"] + fn_lines(sig, req, ens, "decreases", body)


def adj(var, tmp_n):
    """a = s[i]; if (a < 0) a += 256;"""
    return [f"if ((({var} < 0) ? 1 : 0) != 0) {{",
            f"  assert !((({var} + 256) < (-2147483648)) || (2147483647 < ({var} + 256)))",
            f"  {var} := {var} + 256", "}"]


def mk_memcmp(mut=None):
    A, B, N = "p_s1__0", "p_s2__1", "p_n__2"
    aa = Atom(A, "v_s1__0", N, "r", "amt_0", "kl_p_s1__0__0")
    bb = Atom(B, "v_s2__1", N, "r", "amt_1", "kl_p_s2__1__0")
    be = f"pf___vlibc_bytes_equal__0({A}, {B}, 0, {N})"
    req = [f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows(["amt_0", "amt_1"]) + [wfn(A), wfn(B)] + aa.rows() + bb.rows()
    ens = ["((-2147483648) <= res) && (res <= 2147483647)"] + aa.rows() + bb.rows() + [f"(((res == 0) ? 1 : 0) != 0) == {be}"]
    if mut and "nobe" in mut:
        ens = ens[:-1]
    inv = [f"invariant (0 <= v_i__3) && (v_i__3 <= {SIZE_MAX})"] + aa.frame_inv(None) + bb.frame_inv(aa) + [
        "invariant ((v_i__3 <= v_n__2) ? 1 : 0) != 0",
        ("invariant " + pair_eq(A, B, f"offset_of({A})", f"offset_of({A}) + v_i__3")) if not (mut and "inv" in mut.split("_")) else
        f"invariant (((v_i__3 <= v_n__2) ? 1 : 0) != 0) ==> ({be} == pf___vlibc_bytes_equal__0({A}, {B}, v_i__3, v_n__2))",
        f"invariant (((v_i__3 <= v_n__2) ? 1 : 0) != 0) ==> (!(((v_n__2 - v_i__3) < 0) || ({SIZE_MAX} < (v_n__2 - v_i__3))))",
        "decreases v_n__2 - v_i__3"]
    body = ["var v_s1__0: Ref", "var v_s2__1: Ref", "var v_n__2: Int", "var v_i__3: Int", "var v_result__4: Int", "var v_a__5: Int", "var v_b__6: Int",
            "var kl_p_s1__0__0: Perm", "var kl_p_s2__1__0: Perm",
            f"v_s1__0 := {A}", f"v_s2__1 := {B}", f"v_n__2 := {N}",
            f"if (lvloc(block_of({A})) == lvloc(block_of({B}))) {{ }}", "v_i__3 := 0",
            f"if (lvloc(block_of({B})) == lvloc(block_of({A}))) {{ }}",
            aa.keep_init(), bb.keep_init()]
    body += aa.entry_asserts() + bb.entry_asserts()
    body += ["label lh_0", "while (true)"]
    body += indent(inv, 2)
    body.append("{")
    lb = ["if (!(((v_i__3 < v_n__2) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}"]
    lb += read_rows("v_s1__0", "v_i__3") + read_rows("v_s2__1", "v_i__3")
    c1 = "loc(block_of(v_s1__0), offset_of(v_s1__0) + v_i__3)"
    c2 = "loc(block_of(v_s2__1), offset_of(v_s2__1) + v_i__3)"
    if not (mut and "noeq" in mut):
        lb += [f"if (!(((({c1}.v_{F} == {c2}.v_{F}) ? 1 : 0)) != 0)) {{", "  goto l_brk__1", "}"]
    lb += [f"assert !(((v_i__3 + 1) < 0) || ({SIZE_MAX} < (v_i__3 + 1)))", "v_i__3 := v_i__3 + 1"]
    lb += aa.back_edge(None) + bb.back_edge(aa)
    body += indent(lb, 2)
    body.append("}")
    body.append("label l_brk__1")
    # the two lemma calls (ghost code): the loop ended with i == n (all equal) or at a differing index
    lem_all = f"f_lemma_bytes_equal_all__1({A}, {B}, 0, {N}, amt_0 / 2, amt_1 / 2)"
    lem_diff = f"f_lemma_bytes_differ__2({A}, {B}, 0, {N}, v_i__3, amt_0 / 2, amt_1 / 2)"
    if mut and "inv" in mut.split("_"):
        lem_all = "assert true"
        lem_diff = "assert true"
    if mut and "nolemma" in mut:
        lem_all = "assert true"
        lem_diff = "assert true"
    if mut and "noall" in mut:
        lem_all = "assert true"
    if mut and "nodiff" in mut:
        lem_diff = "assert true"
    body += ["v_result__4 := 0",
             "if (((v_i__3 < v_n__2) ? 1 : 0) != 0) {"]
    inner = [lem_diff] + read_rows("v_s1__0", "v_i__3") + read_rows("v_s2__1", "v_i__3") + [
        f"v_a__5 := {c1}.v_{F}", f"v_b__6 := {c2}.v_{F}"] + adj("v_a__5", 0) + adj("v_b__6", 0) + [
        "assert !(((v_a__5 - v_b__6) < (-2147483648)) || (2147483647 < (v_a__5 - v_b__6)))",
        "v_result__4 := v_a__5 - v_b__6" if not (mut and "zero" in mut) else "v_result__4 := 0"]
    body += indent(inner, 2)
    body += ["} else {", "  " + lem_all, "}"]
    body.append("res := v_result__4")
    body += aa.ret_rows(bb) + bb.ret_rows(aa)
    if not (mut and "nobe" in mut):
        body.append(f"assert (((res == 0) ? 1 : 0) != 0) == {be}")
    if mut and "vacuity" in mut:
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_memcmp__4({A}: Ref, {B}: Ref, {N}: Int, amt_0: Perm, amt_1: Perm) returns (res: Int)"
    return ["// C/C++ function `memcmp` (item 14; order by the unsigned value, written arithmetically; the two lemma calls are ghost code)"] + fn_lines(sig, req, ens, "decreases", body)


def ghost_formals(*ps):
    return ", ".join(f"{g}: Int" for g in ps)


def mk_strcpy(mut=None):
    D, S, SL = "p_dst__0", "p_src__1", "sl_src__1"
    cnt = f"({SL} + 1)"
    dd = Atom(D, "v_dst__0", cnt, "w", "amt_0", "kl_p_dst__0__0", must_init=True)
    dd_ens = Atom(D, "v_dst__0", cnt, "w", "amt_0", "kl_p_dst__0__0")
    ss = Atom(S, "v_src__1", cnt, "r", "amt_1", "kl_p_src__1__0")
    req = amount_rows(["amt_0", "amt_1"]) + [wfn(D), wfn(S), bound_row(SL)] + ss.rows() + string_value_rows(S, SL, F) + dd.req_rows()
    ens = dd_ens.rows() + ss.rows() + [same_row(D, S, cnt), f"((res == {D}) ? 1 : 0) != 0"]
    inv = [f"invariant (0 <= v_i__2) && (v_i__2 <= {SIZE_MAX})"] + dd.frame_inv(None) + ss.frame_inv(dd) + [
        f"invariant ((v_i__2 <= {SL}) ? 1 : 0) != 0",
        "invariant " + qr(D, "v_i__2", f"{cell(D)}.d_{F}") + "",
        "invariant " + pair_eq(D, S, f"offset_of({D})", f"offset_of({D}) + v_i__2"),
        f"invariant (((v_i__2 <= {SL}) ? 1 : 0) != 0) ==> (!((({SL} - v_i__2) < 0) || ({SIZE_MAX} < ({SL} - v_i__2))))",
        f"decreases {SL} - v_i__2"]
    body = ["var v_dst__0: Ref", "var v_src__1: Ref", "var v_i__2: Int", "var kl_p_dst__0__0: Perm", "var kl_p_src__1__0: Perm", "var t__0: Ref", "var t__1: Ref",
            f"v_dst__0 := {D}", f"v_src__1 := {S}",
            f"if (lvloc(block_of({D})) == lvloc(block_of({S}))) {{ }}", "v_i__2 := 0",
            f"if (lvloc(block_of({S})) == lvloc(block_of({D}))) {{ }}",
            dd.keep_init(), ss.keep_init()]
    body += dd.entry_asserts() + ss.entry_asserts()
    body += ["label lh_0", "while (true)"]
    body += indent(inv, 2)
    body.append("{")
    cS = "loc(block_of(v_src__1), offset_of(v_src__1) + v_i__2)"
    lb = read_rows("v_src__1", "v_i__2")
    lb += [f"if (!((({cS}.v_{F} != 0) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"]
    lb += ["assert v_dst__0 != null", "assert (v_dst__0 != null) ==> (perm(lvloc(block_of(v_dst__0)).lv) > none)",
           "assert !(((offset_of(v_dst__0) + v_i__2) < 0) || (len(block_of(v_dst__0)) <= (offset_of(v_dst__0) + v_i__2)))"]
    lb += read_rows("v_src__1", "v_i__2")
    lb += ["t__0 := loc(block_of(v_dst__0), offset_of(v_dst__0) + v_i__2)",
           f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
           f"t__0.v_{F} := {cS}.v_{F}", f"t__0.d_{F} := true",
           f"assert !(((v_i__2 + 1) < 0) || ({SIZE_MAX} < (v_i__2 + 1)))", "v_i__2 := v_i__2 + 1"]
    lb += dd.back_edge(None) + ss.back_edge(dd)
    body += indent(lb, 2)
    body.append("}")
    body.append("label l_brk__1")
    # dst[i] = '\0'
    body += ["assert v_dst__0 != null", "assert (v_dst__0 != null) ==> (perm(lvloc(block_of(v_dst__0)).lv) > none)",
             "assert !(((offset_of(v_dst__0) + v_i__2) < 0) || (len(block_of(v_dst__0)) <= (offset_of(v_dst__0) + v_i__2)))",
             "t__1 := loc(block_of(v_dst__0), offset_of(v_dst__0) + v_i__2)",
             f"assert !((perm(t__1.v_{F}) != write) || (perm(t__1.d_{F}) != write))",
             f"t__1.v_{F} := {0 if mut != 'nonzero' else 1}", f"t__1.d_{F} := true"]
    body.append("res := v_dst__0")
    body += dd_ens.ret_rows(ss) + ss.ret_rows(dd)
    body.append("assert " + same_row(D, S, cnt))
    body.append(f"assert ((res == {D}) ? 1 : 0) != 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_strcpy__5({D}: Ref, {S}: Ref, {SL}: Int, amt_0: Perm, amt_1: Perm) returns (res: Ref)"
    return ["// C/C++ function `strcpy` (item 14: cerastes_string(src), owns_range(dst, strlen(src) + 1) with must_init)"] + fn_lines(sig, req, ens, "decreases", body)


def mk_strcmp(mut=None):
    A, B, SA, SB = "p_s1__0", "p_s2__1", "sl_s1__0", "sl_s2__1"
    aa = Atom(A, "v_s1__0", f"({SA} + 1)", "r", "amt_0", "kl_p_s1__0__0")
    bb = Atom(B, "v_s2__1", f"({SB} + 1)", "r", "amt_1", "kl_p_s2__1__0")
    be = f"pf___vlibc_bytes_equal__0({A}, {B}, 0, {SA})"
    req = amount_rows(["amt_0", "amt_1"]) + [wfn(A), wfn(B), bound_row(SA), bound_row(SB)] + aa.rows() + string_value_rows(A, SA, F) + bb.rows() + string_value_rows(B, SB, F)
    ens = ["((-2147483648) <= res) && (res <= 2147483647)"] + aa.rows() + bb.rows() + [
        f"(((res == 0) ? 1 : 0) != 0) == ((({SA} == {SB}) ? 1 : 0) != 0 && {be})"]
    inv = [f"invariant (0 <= v_i__2) && (v_i__2 <= {SIZE_MAX})"] + aa.frame_inv(None) + bb.frame_inv(aa) + [
        f"invariant ((v_i__2 <= {SA}) ? 1 : 0) != 0",
        f"invariant ((v_i__2 <= {SB}) ? 1 : 0) != 0",
        "invariant " + pair_eq(A, B, f"offset_of({A})", f"offset_of({A}) + v_i__2"),
        f"decreases {SA} - v_i__2"]
    c1 = "loc(block_of(v_s1__0), offset_of(v_s1__0) + v_i__2)"
    c2 = "loc(block_of(v_s2__1), offset_of(v_s2__1) + v_i__2)"
    body = ["var v_s1__0: Ref", "var v_s2__1: Ref", "var v_i__2: Int", "var v_a__3: Int", "var v_b__4: Int",
            "var kl_p_s1__0__0: Perm", "var kl_p_s2__1__0: Perm",
            f"v_s1__0 := {A}", f"v_s2__1 := {B}",
            f"if (lvloc(block_of({A})) == lvloc(block_of({B}))) {{ }}", "v_i__2 := 0",
            f"if (lvloc(block_of({B})) == lvloc(block_of({A}))) {{ }}",
            aa.keep_init(), bb.keep_init()]
    body += aa.entry_asserts() + bb.entry_asserts()
    body += ["label lh_0", "while (true)"]
    body += indent(inv, 2)
    body.append("{")
    lb = read_rows("v_s1__0", "v_i__2")
    lb += [f"if (!((({c1}.v_{F} != 0) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"]
    lb += read_rows("v_s1__0", "v_i__2") + read_rows("v_s2__1", "v_i__2")
    if not (mut and "noeq" in mut):
        lb += [f"if (!(((({c1}.v_{F} == {c2}.v_{F}) ? 1 : 0)) != 0)) {{", "  goto l_brk__1", "}"]
    lb += [f"assert !(((v_i__2 + 1) < 0) || ({SIZE_MAX} < (v_i__2 + 1)))", "v_i__2 := v_i__2 + 1"]
    lb += aa.back_edge(None) + bb.back_edge(aa)
    body += indent(lb, 2)
    body.append("}")
    body.append("label l_brk__1")
    ldiff = f"f_lemma_bytes_differ__2({A}, {B}, 0, {SA}, v_i__2, amt_0 / 2, amt_1 / 2)"
    lall = f"f_lemma_bytes_equal_all__1({A}, {B}, 0, {SA}, amt_0 / 2, amt_1 / 2)"
    if mut and "nolemma" in mut:
        ldiff = lall = "assert true"
    # the ghost calls: only under sl1 == sl2 the second range holds sl1 cells
    body += [f"if (({SA} == {SB}) && (v_i__2 < {SA})) {{", "  " + ldiff, "}",
             f"if (({SA} == {SB}) && (v_i__2 == {SA})) {{", "  " + lall, "}"]
    body += read_rows("v_s1__0", "v_i__2") + read_rows("v_s2__1", "v_i__2")
    body += [f"v_a__3 := {c1}.v_{F}", f"v_b__4 := {c2}.v_{F}"] + adj("v_a__3", 0) + adj("v_b__4", 0)
    body += ["assert !(((v_a__3 - v_b__4) < (-2147483648)) || (2147483647 < (v_a__3 - v_b__4)))", "res := v_a__3 - v_b__4"]
    body += aa.ret_rows(bb) + bb.ret_rows(aa)
    body.append(f"assert (((res == 0) ? 1 : 0) != 0) == ((({SA} == {SB}) ? 1 : 0) != 0 && {be})")
    if mut and "vacuity" in mut:
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_strcmp__6({A}: Ref, {B}: Ref, {SA}: Int, {SB}: Int, amt_0: Perm, amt_1: Perm) returns (res: Int)"
    return ["// C/C++ function `strcmp` (item 14: both strings; the ghost lemma calls only under strlen(s1) == strlen(s2), where s2's range holds strlen(s1) cells)"] + fn_lines(sig, req, ens, "decreases", body)


CREM = ["function c_rem(a: Int, b: Int): Int", "{",
        "  (b == 0 ? 0 : (a >= 0 ? (b > 0 ? (a % b) : (a % (-b))) : (b > 0 ? (-((-a) % b)) : (-((-a) % (-b))))))", "}"]


def prog(name, head, methods, lemmas=False, crem=False, helpers_=True, expect="verified", fz=False, hens=False):
    import os
    lines = [f"// expect: {expect}"] + head + ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += fields([F]) + [""] + block_dom() + [""]
    if crem:
        lines += CREM + [""]
    if fz:
        lines += gen_a.str_fz(F) + [""]
    if helpers_:
        lines += (helpers_ens() if hens else helpers()) + [""]
    if lemmas:
        lines += ["// C/C++ function `bytes_equal_all` (a lemma, record 0074 item 16: its body is the induction; the recursive call lends half so the values stay framed)"] + lemma_eq_all() + [""]
        lines += ["// C/C++ function `bytes_differ` (a lemma: a differing index in [i, n) makes the helper false)"] + lemma_differ() + [""]
    for m in methods:
        lines += m + [""]
    path = os.path.join(gen_a.OUT, name + ".vpr")
    open(path, "w").write("\n".join(lines).rstrip("\n") + "\n")
    return path


if __name__ == "__main__":
    which = sys.argv[1:] or ["memcpy"]
    if "memcpy" in which:
        prog("s61_c_memcpy", H(["S61 (c) item 14's memcpy: `owns_range(dest, n)` with must_init and `reads_range(src, n)`, back with `cerastes_forall(__vlibc_byte_same, dest, src, n)` and `r == dest`; the index loop `for (i = 0; i < n; ++i) dest[i] = src[i];` with the invariant `i <= n && forall(byte_same, dest, src, i)`. Hand-emitted (one trigger over both cell terms, 0061 item 6). Verifies."]), [mk_memcpy()], helpers_=False)
        prog("s61_c_memcpy_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memcpy.vpr."]), [mk_memcpy("vacuity")], helpers_=False)
        prog("s61_c_memcpy_zero_fail", H(["S61 (c) twin of s61_c_memcpy.vpr: the loop stores 0 instead of src[i]: the loop invariant `dest[k] == src[k]` is not preserved."]), [mk_memcpy("zero")], helpers_=False)
    if "memset" in which:
        prog("s61_c_memset", H(["S61 (c) item 14's memset: `-128 <= c <= 255 && owns_range(s, n)` with must_init, back with `forall(byte_is, s, c, n)` (`s[k] == (c > 127 ? c - 256 : c)`, the plain char the byte c becomes) and `r == s`; the body computes the byte as `c % 256` (prelude c_rem), adds 256 when negative, subtracts 256 when above 127. Verifies for every c in -128 .. 255."]), [mk_memset()], helpers_=False, crem=True)
        prog("s61_c_memset_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memset.vpr."]), [mk_memset("vacuity")], helpers_=False, crem=True)
        prog("s61_c_memset_range_fail", H(["S61 (c) twin of s61_c_memset.vpr without the requires `-128 <= c && c <= 255`: for c = -129 the byte is 127 but the contract says -129: the loop invariant / ensures fails (the range of c is what makes `c - 256` the plain char)."]), [mk_memset("norange")], helpers_=False, crem=True)
        prog("s61_c_memset_off_fail", H(["S61 (c) twin of s61_c_memset.vpr: the loop stores 0 instead of the byte: the invariant `s[k] == value` is not preserved."]), [mk_memset("off")], helpers_=False, crem=True)
    if "memcmp" in which:
        prog("s61_c_memcmp", H(["S61 (c) item 14's memcmp: both ranges read; back with `(r == 0) == __vlibc_bytes_equal(s1, s2, 0, n)`; the loop `while (i < n && s1[i] == s2[i]) ++i;`, the order by the unsigned value written arithmetically (`a += 256` when negative); two ghost lemma calls after the loop (bytes_equal_all when i == n; bytes_differ at the differing index). Verifies."]), [mk_memcmp()], lemmas=True)
        prog("s61_c_memcmp_nolemma_fail", H(["S61 (c) twin of s61_c_memcmp.vpr with the lemma calls replaced by `assert true`: the equivalence with the recursive helper is not provable without them (the lemma is needed)."]), [mk_memcmp("nolemma")], lemmas=True)
        prog("s61_c_memcmp_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memcmp.vpr."]), [mk_memcmp("vacuity")], lemmas=True)
    if "memcmp_inv" in which:
        prog("s61_c_memcmp_inv", H(["S61 (c) item 14's memcmp, second form: the loop invariant is `__vlibc_bytes_equal(s1, s2, 0, n) == __vlibc_bytes_equal(s1, s2, i, n)` (with `i <= n`), so the recursive helper's one-step unfolding is all the proof needs: no lemma, no ghost call. Verifies."]), [mk_memcmp("inv")], lemmas=False)
        prog("s61_c_memcmp_inv_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memcmp_inv.vpr."]), [mk_memcmp("inv_vacuity")], lemmas=False)
        prog("s61_c_memcmp_inv_wrongresult_fail", H(["S61 (c) twin of s61_c_memcmp_inv.vpr: the result is forced to 0 at a differing byte: the equivalence with the helper fails."]), [mk_memcmp("inv_zero")], lemmas=False)
    if "scratch_memcmp" in which:
        prog("../scratch/mc_nobe", ["// scratch"], [mk_memcmp("nobe")], lemmas=True)
        prog("../scratch/mc_nodiff", ["// scratch"], [mk_memcmp("nobe_nodiff")], lemmas=True)
        prog("../scratch/mc_noall", ["// scratch"], [mk_memcmp("nobe_noall")], lemmas=True)
        prog("../scratch/mc_loop", ["// scratch"], [mk_memcmp("nobe_nolemma")], lemmas=False)
    if "strcpy" in which:
        prog("s61_c_strcpy", H(["S61 (c) item 14's strcpy: `cerastes_string(src)` and `owns_range(dst, strlen(src) + 1)` with must_init, back with `forall(byte_same, dst, src, strlen(src) + 1)` and `r == dst`; `while (src[i] != 0) { dst[i] = src[i]; ++i; } dst[i] = 0;`. Verifies."]), [mk_strcpy()], helpers_=False)
        prog("s61_c_strcpy_nonzero_fail", H(["S61 (c) twin of s61_c_strcpy.vpr: the terminator store writes 1: the quantified ensures at the end fails."]), [mk_strcpy("nonzero")], helpers_=False)
        prog("s61_c_strcpy_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_strcpy.vpr."]), [mk_strcpy("vacuity")], helpers_=False)
    if "strcmp" in which:
        prog("s61_c_strcmp", H(["S61 (c) item 14's strcmp: both strings; back with `(r == 0) == (strlen(s1) == strlen(s2) && __vlibc_bytes_equal(s1, s2, 0, strlen(s1)))` (the helper's second range is well formed only under the left conjunct); the loop `while (s1[i] != 0 && s1[i] == s2[i]) ++i;` and the two lemma calls under strlen(s1) == strlen(s2). Verifies."]), [mk_strcmp()], lemmas=True)
        prog("s61_c_strcmp_nolemma_fail", H(["S61 (c) twin of s61_c_strcmp.vpr without the lemma calls: the equivalence fails."]), [mk_strcmp("nolemma")], lemmas=True)
        prog("s61_c_strcmp_noeq_fail", H(["S61 (c) twin of s61_c_strcmp.vpr: the loop ignores s2 (`while (s1[i] != 0) ++i;`): the invariant `forall(byte_same, s1, s2, i)` is not preserved."]), [mk_strcmp("nolemma_noeq")], hens=True)
    prog("s61_c_strcmp_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_strcmp.vpr."]), [mk_strcmp("vacuity")], lemmas=True)
    print("ok")


def mk_cmploop():
    """the memcmp loop as its own method (a helper in the vlibc source): returns the first index where the bytes differ, or n"""
    A, B, N = "p_a__0", "p_b__1", "p_n__2"
    aa = Atom(A, "v_s1__0", N, "r", "amt_0", "kl_p_a__0__0")
    bb = Atom(B, "v_s2__1", N, "r", "amt_1", "kl_p_b__1__0")
    c1 = "loc(block_of(v_s1__0), offset_of(v_s1__0) + v_i__3)"
    c2 = "loc(block_of(v_s2__1), offset_of(v_s2__1) + v_i__3)"
    req = [f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows(["amt_0", "amt_1"]) + [wfn(A), wfn(B)] + aa.rows() + bb.rows()
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})"] + aa.rows() + bb.rows() + [
        f"((res <= {N}) ? 1 : 0) != 0", pair_eq(A, B, f"offset_of({A})", f"offset_of({A}) + res"),
        f"((res < {N}) ? 1 : 0) != 0 ==> (loc(block_of({A}), offset_of({A}) + res).v_{F} != loc(block_of({B}), offset_of({B}) + res).v_{F})"]
    inv = [f"invariant (0 <= v_i__3) && (v_i__3 <= {SIZE_MAX})"] + aa.frame_inv(None) + bb.frame_inv(aa) + [
        "invariant ((v_i__3 <= v_n__2) ? 1 : 0) != 0",
        "invariant " + pair_eq(A, B, f"offset_of({A})", f"offset_of({A}) + v_i__3"),
        f"invariant (((v_i__3 <= v_n__2) ? 1 : 0) != 0) ==> (!(((v_n__2 - v_i__3) < 0) || ({SIZE_MAX} < (v_n__2 - v_i__3))))",
        "decreases v_n__2 - v_i__3"]
    body = ["var v_s1__0: Ref", "var v_s2__1: Ref", "var v_n__2: Int", "var v_i__3: Int", "var kl_p_a__0__0: Perm", "var kl_p_b__1__0: Perm",
            f"v_s1__0 := {A}", f"v_s2__1 := {B}", f"v_n__2 := {N}",
            f"if (lvloc(block_of({A})) == lvloc(block_of({B}))) {{ }}", "v_i__3 := 0",
            f"if (lvloc(block_of({B})) == lvloc(block_of({A}))) {{ }}", aa.keep_init(), bb.keep_init()]
    body += aa.entry_asserts() + bb.entry_asserts()
    body += ["label lh_0", "while (true)"]
    body += indent(inv, 2)
    body.append("{")
    lb = ["if (!(((v_i__3 < v_n__2) ? 1 : 0) != 0)) {", "  goto l_brk__1", "}"]
    lb += read_rows("v_s1__0", "v_i__3") + read_rows("v_s2__1", "v_i__3")
    lb += [f"if (!(((({c1}.v_{F} == {c2}.v_{F}) ? 1 : 0)) != 0)) {{", "  goto l_brk__1", "}",
           f"assert !(((v_i__3 + 1) < 0) || ({SIZE_MAX} < (v_i__3 + 1)))", "v_i__3 := v_i__3 + 1"]
    lb += aa.back_edge(None) + bb.back_edge(aa)
    body += indent(lb, 2)
    body += ["}", "label l_brk__1", "res := v_i__3"]
    body += aa.ret_rows(bb) + bb.ret_rows(aa)
    body += ["goto l_end", "assert false", "label l_end"]
    return ["// C/C++ function `first_diff` (the memcmp loop as a helper of the vlibc source: the index of the first differing byte, or n)"] + fn_lines(
        f"method f_first_diff__7({A}: Ref, {B}: Ref, {N}: Int, amt_0: Perm, amt_1: Perm) returns (res: Int)", req, ens, "decreases", body)


def mk_memcmp_split(mut=None):
    A, B, N = "p_s1__0", "p_s2__1", "p_n__2"
    aa = Atom(A, "v_s1__0", N, "r", "amt_0", "kl_a")
    bb = Atom(B, "v_s2__1", N, "r", "amt_1", "kl_b")
    be = f"pf___vlibc_bytes_equal__0({A}, {B}, 0, {N})"
    req = [f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows(["amt_0", "amt_1"]) + [wfn(A), wfn(B)] + aa.rows() + bb.rows()
    ens = ["((-2147483648) <= res) && (res <= 2147483647)"] + aa.rows() + bb.rows() + ([f"(((res == 0) ? 1 : 0) != 0) == {be}"] if mut != "nobe" else [])
    c1 = "loc(block_of(v_s1__0), offset_of(v_s1__0) + v_i__3)"
    c2 = "loc(block_of(v_s2__1), offset_of(v_s2__1) + v_i__3)"
    body = ["var v_s1__0: Ref", "var v_s2__1: Ref", "var v_n__2: Int", "var v_i__3: Int", "var v_result__4: Int", "var v_a__5: Int", "var v_b__6: Int",
            f"v_s1__0 := {A}", f"v_s2__1 := {B}", f"v_n__2 := {N}",
            f"v_i__3 := f_first_diff__7({A}, {B}, {N}, amt_0 / 2, amt_1 / 2)",
            "v_result__4 := 0", "if (((v_i__3 < v_n__2) ? 1 : 0) != 0) {"]
    inner = [f"f_lemma_bytes_differ__2({A}, {B}, 0, {N}, v_i__3, amt_0 / 2, amt_1 / 2)"] + read_rows("v_s1__0", "v_i__3") + read_rows("v_s2__1", "v_i__3") + [
        f"v_a__5 := {c1}.v_{F}", f"v_b__6 := {c2}.v_{F}"] + adj("v_a__5", 0) + adj("v_b__6", 0) + [
        "assert !(((v_a__5 - v_b__6) < (-2147483648)) || (2147483647 < (v_a__5 - v_b__6)))", "v_result__4 := v_a__5 - v_b__6"]
    body += indent(inner, 2)
    body += ["} else {", f"  f_lemma_bytes_equal_all__1({A}, {B}, 0, {N}, amt_0 / 2, amt_1 / 2)", "}", "res := v_result__4"]
    body += aa.ret_rows(bb) + bb.ret_rows(aa)
    if mut != "nobe":
        body.append(f"assert (((res == 0) ? 1 : 0) != 0) == {be}")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    return ["// C/C++ function `memcmp` (split: the loop is the helper first_diff; the lemma calls are outside any loop)"] + fn_lines(
        f"method f_memcmp__4({A}: Ref, {B}: Ref, {N}: Int, amt_0: Perm, amt_1: Perm) returns (res: Int)", req, ens, "decreases", body)


if __name__ == "__main__" and "memcmp_split" in sys.argv:
    prog("s61_c_memcmp_split", H(["S61 (c) item 14's memcmp with the loop moved into a helper method `first_diff` of the vlibc source (the index of the first differing byte or n, with the quantified equality below it), and the two lemma calls outside any loop. Verifies if the cost of the equivalence with the recursive helper comes from loops."]), [mk_cmploop(), mk_memcmp_split()], lemmas=True)

if __name__ == "__main__" and "memcmp_split_scratch" in sys.argv:
    prog("../scratch/ms_nobe", ["// scratch"], [mk_cmploop(), mk_memcmp_split("nobe")], lemmas=True)


if __name__ == "__main__" and "ens" in sys.argv:
    prog("s61_c_memcmp", H(["S61 (c) item 14's memcmp: both ranges read; back with `(r == 0) == __vlibc_bytes_equal(s1, s2, 0, n)`; the loop `while (i < n && s1[i] == s2[i]) ++i;` with the invariant `i <= n && forall(byte_same, s1, s2, i)`, the order by the unsigned value written arithmetically. The helper `__vlibc_bytes_equal` (recursive from the front, measure n - i) carries its own two-way ensures (result iff every k in [i, n) has a[k] == b[k]), proved by its own recursion: no lemma and no ghost call in the body. Verifies."]), [mk_memcmp("nolemma")], hens=True)
    prog("s61_c_memcmp_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memcmp.vpr."]), [mk_memcmp("nolemma_vacuity")], hens=True)
    prog("s61_c_memcmp_noeq_fail", H(["S61 (c) twin of s61_c_memcmp.vpr: the loop does not stop at a differing byte (`while (i < n) ++i;`): the invariant `forall(byte_same, s1, s2, i)` is not preserved."]), [mk_memcmp("nolemma_noeq")], hens=True)
    prog("s61_c_helper_ens_wrong_fail", H(["S61 (c) twin: the helper's converse ensures is weakened to `result ==> forall k in [i, n): a[k] == b[k] + 0` hmm"]), [], hens=False) if False else None


if __name__ == "__main__" and "strcmp_ens" in sys.argv:
    prog("s61_c_strcmp", H(["S61 (c) item 14's strcmp: both strings; back with `(r == 0) == (strlen(s1) == strlen(s2) && __vlibc_bytes_equal(s1, s2, 0, strlen(s1)))` (the helper's second range is well formed only under the left conjunct); the loop `while (s1[i] != 0 && s1[i] == s2[i]) ++i;` with the invariants `i <= strlen(s1) && i <= strlen(s2) && forall(byte_same, s1, s2, i)`; the helper carries its own two-way ensures (no lemma). Verifies."]), [mk_strcmp("nolemma")], hens=True)
    prog("s61_c_strcmp_noeq_fail", H(["S61 (c) twin of s61_c_strcmp.vpr: the loop ignores s2 (`while (s1[i] != 0) ++i;`): the invariant `forall(byte_same, s1, s2, i)` is not preserved."]), [mk_strcmp("nolemma_noeq")], hens=True)
    prog("s61_c_strcmp_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_strcmp.vpr."]), [mk_strcmp("nolemma_vacuity")], hens=True)


def range_call_rows(t, cnt, amt_var, owned=False, must_init=False, F=F):
    """the rows before a range call (0060 item 6): t the pointer temp, cnt the count term (a temp or a literal)"""
    L = [f"assert (((({t} != null) && {wfn_inner(t)}) && (0 <= {cnt})) && ((offset_of({t}) + {cnt}) <= len(block_of({t}))))"]
    c = f"loc(block_of({t}), offset_of({t}))"
    if owned:
        L.append(f"assert perm(lvloc(block_of({t})).lv) > none")
        L.append(f"{amt_var} := perm(lvloc(block_of({t})).lv) / 2")
    else:
        L.append(f"assert !(({cnt} > 0) && ((perm({c}.v_{F}) == none) || (perm({c}.d_{F}) == none)))")
        L.append(f"assert perm(lvloc(block_of({t})).lv) > none")
        L.append(f"{amt_var} := {lend_amount(t, cnt, F)}")
    L += [f"assert none < {amt_var}", f"assert {amt_var} < write"]
    a = "" if owned else f", {amt_var}"
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.v_{F}{a})"))
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.d_{F}{a})"))
    if not must_init:
        L.append("assert " + qr(t, cnt, f"{cell(t)}.d_{F}"))
    L.append("assert " + qr(t, cnt, f"({cell(t)}.d_{F} ==> (({lo_s(lo)} <= {cell(t)}.v_{F}) && ({cell(t)}.v_{F} <= {hi})))"))
    L.append(f"assert perm(lvloc(block_of({t})).lv) >= {amt_var}")
    return L


def exit_array(v, n, F=F):
    return [f"assert forall k: Int :: {{ loc(block_of({v}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({v}), k).v_{F})",
            f"assert forall k: Int :: {{ loc(block_of({v}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({v}), k).d_{F})",
            f"assert perm(lvloc(block_of({v})).lv) == write",
            f"exhale forall k: Int :: {{ loc(block_of({v}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({v}), k).v_{F})",
            f"exhale forall k: Int :: {{ loc(block_of({v}), k) }} ((0 <= k) && (k < {n})) ==> acc(loc(block_of({v}), k).d_{F})",
            f"exhale acc(lvloc(block_of({v})).lv)"]


def mk_test_memcpy(mut=None):
    """void test(void) { char buffer1[7] = "Hello!"; char buffer2[7]; memcpy(buffer2, buffer1, 7); CERASTES_CHECK(buffer2[5] == '!'); }   (the port of VeriFast's memcpy.c test)"""
    data = [72, 101, 108, 108, 111, 33, 0]
    L = ["var v_buffer1__0: Ref", "var v_buffer2__1: Ref"] + [f"var t__{i}: Ref" for i in range(0, 7)] + [
        "var t__7: Ref", "var t__8: Int", "var t__9: Perm", "var t__10: Ref", "var t__11: Int", "var t__12: Perm", "var t__13: Ref"]
    L += [f"v_buffer1__0 := alloc_arr_{F}(7)", f"v_buffer2__2 := alloc_arr_{F}(7)".replace("v_buffer2__2", "v_buffer2__1")]
    for idx, v in enumerate(data):
        L += store_const(f"t__{idx}", "v_buffer1__0", F, v, idx)
    L += ["assert !(((offset_of(v_buffer2__1) + 0) < 0) || (len(block_of(v_buffer2__1)) < (offset_of(v_buffer2__1) + 0)))",
          "t__7 := loc(block_of(v_buffer2__1), offset_of(v_buffer2__1) + 0)",
          "assert !(((offset_of(v_buffer1__0) + 0) < 0) || (len(block_of(v_buffer1__0)) < (offset_of(v_buffer1__0) + 0)))",
          "t__10 := loc(block_of(v_buffer1__0), offset_of(v_buffer1__0) + 0)",
          "t__8 := 7", "t__11 := 7",
          "assert lvloc(block_of(t__7)) != lvloc(block_of(t__10))"]
    L += range_call_rows("t__7", "t__8", "t__9", owned=True, must_init=True)
    L += range_call_rows("t__10", "t__11", "t__12", owned=False)
    L += ["t__13 := f_memcpy__2(t__7, t__10, 7, t__9, t__12)",
          "assert !(((offset_of(v_buffer2__1) + 5) < 0) || (len(block_of(v_buffer2__1)) <= (offset_of(v_buffer2__1) + 5)))",
          f"assert perm(loc(block_of(v_buffer2__1), offset_of(v_buffer2__1) + 5).v_{F}) > none",
          f"assert loc(block_of(v_buffer2__1), offset_of(v_buffer2__1) + 5).d_{F}",
          f"assert ((loc(block_of(v_buffer2__1), offset_of(v_buffer2__1) + 5).v_{F} == {33 if mut != 'wrong' else 34}) ? 1 : 0) != 0"]
    L += exit_array("v_buffer2__1", 7) + exit_array("v_buffer1__0", 7)
    if mut == "vacuity":
        L.append("assert false")
    L += ["goto l_end", "assert false", "label l_end"]
    return ["// C/C++ function `test` (VeriFast's memcpy.c: `char buffer1[7] = \"Hello!\"; char buffer2[7]; memcpy(buffer2, buffer1, 7); assert(buffer2[5] == '!');`)"] + fn_lines("method f_test__9()", [], [], "decreases", L)


def alloc_both():
    return alloc_arr(F) if False else gen_a.alloc_arr(F)


def prog2(name, head, methods, **kw):
    """like prog, with the trusted allocation of the local arrays"""
    import os
    lines = ["// expect: verified"] + head + ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += fields([F]) + [""] + block_dom() + [""]
    if kw.get("crem"):
        lines += CREM + [""]
    if kw.get("fz"):
        lines += gen_a.str_fz(F) + [""]
    lines += gen_a.alloc_arr(F) + [""]
    if kw.get("hens"):
        lines += helpers_ens() + [""]
    for m in methods:
        lines += m + [""]
    open(os.path.join(gen_a.OUT, name + ".vpr"), "w").write("\n".join(lines).rstrip("\n") + "\n")


if __name__ == "__main__" and "callers" in sys.argv:
    prog2("s61_c_memcpy_test", H(["S61 (c) the port of VeriFast's memcpy.c `test()` (ports.md section 3.2): `char buffer1[7] = \"Hello!\"; char buffer2[7]; memcpy(buffer2, buffer1, 7); CERASTES_CHECK(buffer2[5] == '!');` through item 14's contract (the quantified `forall(byte_same, dest, src, n)` of the ensures instantiated at index 5). Verifies."]), [mk_memcpy(), mk_test_memcpy()])
    prog2("s61_c_memcpy_test_wrong_fail", H(["S61 (c) twin of s61_c_memcpy_test.vpr: the check claims buffer2[5] == '\"' (34): fails."]), [mk_memcpy(), mk_test_memcpy("wrong")])
    prog2("s61_c_memcpy_test_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_memcpy_test.vpr."]), [mk_memcpy(), mk_test_memcpy("vacuity")])


def mk_test_strcpy(mut=None):
    """size_t test2(void) ensures r == 3 { char src[4] = "abc"; char dst[4]; strcpy(dst, src); size_t n = strlen(dst); return n; }"""
    data = [97, 98, 99, 0]
    L = ["var v_src__0: Ref", "var v_dst__1: Ref", "var v_n__2: Int"] + [f"var t__{i}: Ref" for i in range(0, 4)] + [
        "var t__4: Ref", "var t__5: Int", "var t__6: Perm", "var t__7: Perm", "var t__8: Ref", "var t__9: Ref", "var t__10: Int", "var t__11: Perm", "var t__12: Int",
        "var t__13: Int", "var t__14: Int"]
    L += [f"v_src__0 := alloc_arr_{F}(4)", f"v_dst__1 := alloc_arr_{F}(4)"]
    for idx, v in enumerate(data):
        L += store_const(f"t__{idx}", "v_src__0", F, v, idx)
    # strcpy(dst, src): src is a named local array: its ghost is str_fz(...) - off with the row "some element is 0"
    L += ["assert !(((offset_of(v_src__0) + 0) < 0) || (len(block_of(v_src__0)) < (offset_of(v_src__0) + 0)))",
          "t__4 := loc(block_of(v_src__0), offset_of(v_src__0) + 0)",
          f"assert exists k: Int :: {{ loc(block_of(t__4), k) }} (offset_of(t__4) <= k) && (k < 4) && (loc(block_of(t__4), k).v_{F} == 0)",
          "t__5 := str_fz(block_of(t__4), offset_of(t__4), 4) - offset_of(t__4)",
          "assert !(((offset_of(v_dst__1) + 0) < 0) || (len(block_of(v_dst__1)) < (offset_of(v_dst__1) + 0)))",
          "t__8 := loc(block_of(v_dst__1), offset_of(v_dst__1) + 0)",
          "assert lvloc(block_of(t__8)) != lvloc(block_of(t__4))"]
    L += call_rows("t__4", "t__5", F, "t__6")
    L += range_call_rows("t__8", "(t__5 + 1)", "t__7", owned=True, must_init=True)
    L += ["t__9 := f_strcpy__5(t__8, t__4, t__5, t__7, t__6)"]
    # strlen(dst): the same case (iii) over dst, its terminator learned from the quantified ensures of strcpy
    if mut != "nohint":
        L += read_rows("v_dst__1", 3) + [f"assert ((loc(block_of(v_dst__1), offset_of(v_dst__1) + 3).v_{F} == 0) ? 1 : 0) != 0"]
    L += ["assert !(((offset_of(v_dst__1) + 0) < 0) || (len(block_of(v_dst__1)) < (offset_of(v_dst__1) + 0)))",
          "t__9 := loc(block_of(v_dst__1), offset_of(v_dst__1) + 0)",
          f"assert exists k: Int :: {{ loc(block_of(t__9), k) }} (offset_of(t__9) <= k) && (k < 4) && (loc(block_of(t__9), k).v_{F} == 0)",
          "t__10 := str_fz(block_of(t__9), offset_of(t__9), 4) - offset_of(t__9)"]
    L += call_rows("t__9", "t__10", F, "t__11")
    L += ["t__12 := f_strlen__0(t__9, t__10, t__11)", "v_n__2 := t__12"]
    L.append(f"assert ((v_n__2 == {3 if mut != 'wrong' else 2}) ? 1 : 0) != 0")
    L.append("res := v_n__2")
    L += exit_array("v_dst__1", 4) + exit_array("v_src__0", 4)
    if mut == "vacuity":
        L.append("assert false")
    L += ["goto l_end", "assert false", "label l_end"]
    return ["// C/C++ function `test2` (strlen after strcpy: the copy's quantified ensures gives dst the terminator and the non-zero cells)"] + fn_lines(
        "method f_test2__8() returns (res: Int)", [], [f"(0 <= res) && (res <= {SIZE_MAX})", "((res == 3) ? 1 : 0) != 0"], "decreases", L)


if __name__ == "__main__" and "callers2" in sys.argv:
    ms = lambda mut: [gen_a.strlen_method(F), mk_strcpy(), mk_test_strcpy(mut)]
    prog2("s61_c_strcpy_strlen", H(["S61 (c) `strlen` after `strcpy`: `char src[4] = \"abc\"; char dst[4]; strcpy(dst, src); strlen(dst) == 3`: the caller learns dst's terminator and its non-zero cells only from strcpy's quantified ensures `forall(byte_same, dst, src, strlen(src) + 1)`, then supplies strlen's ghost with `str_fz` and the row \"some element of dst[0 .. 4) is 0\". The user's `CERASTES_CHECK(dst[3] == 0)` (emitted as the place rows and an assert before the call) is the witness for the existential row. Verifies."]), ms(None), fz=True)
    prog2("s61_c_strcpy_strlen_nohint_fail", H(["S61 (c) twin of s61_c_strcpy_strlen.vpr without the user's `CERASTES_CHECK(dst[3] == 0)`: the row \"some element of dst[0 .. 4) is 0\" at strlen(dst) fails (the witness cell is a term the proof does not mention: the zero is known only through strcpy's quantified ensures). About 45 s."]), ms("nohint"), fz=True)
    prog2("s61_c_strcpy_strlen_wrong_fail", H(["S61 (c) twin of s61_c_strcpy_strlen.vpr: the check claims 2."]), ms("wrong"), fz=True)
    prog2("s61_c_strcpy_strlen_vacuity_fail", H(["S61 (c) vacuity twin of s61_c_strcpy_strlen.vpr."]), ms("vacuity"), fz=True)
