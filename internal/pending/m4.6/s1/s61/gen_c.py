#!/usr/bin/env python3
"""Spike S61 (c): the six bodies of vlibc's <string.h> against item 14's contracts, hand-emitted (simplified `pf_` helpers).

Plain `char` = signed char cell (v_schar).  Every row is Viper that the encoder's lowering of the C contract would
mean; the quantified rows are the one-binder form of 0061 item 6's `cerastes_forall` lowering (the emitted form has
two binders q0, q1 for two read classes; see the report)."""
import os
import sys
from lib import *
import gen_a
from gen_a import fixture as _unused, H

OUT = gen_a.OUT
F = "schar"
lo, hi = CHAR[F]


def pair_eq(d, s, lo_k, hi_k, F=F):
    """the two-binder form of 0061 item 6 (two read classes, one trigger over both terms): d[q0] == s[q1] for q0 in [lo_k, hi_k), q1 = offset_of(s) + (q0 - offset_of(d))"""
    if os.environ.get("S61_SINGLE"):
        return (f"forall q0: Int :: {{ loc(block_of({d}), q0) }} ((({lo_k}) <= q0) && (q0 < ({hi_k}))) ==> "
                f"(loc(block_of({d}), q0).v_{F} == loc(block_of({s}), offset_of({s}) + (q0 - offset_of({d}))).v_{F})")
    return (f"forall q0: Int, q1: Int :: {{ loc(block_of({d}), q0), loc(block_of({s}), q1) }} "
            f"((((({lo_k}) <= q0) && (q0 < ({hi_k}))) && (q1 == (offset_of({s}) + (q0 - offset_of({d}))))) ==> "
            f"({'loc(block_of(%s), q0)' % d}.v_{F} == loc(block_of({s}), q1).v_{F}))")


def same_row(d, s, cnt, F=F):
    """cerastes_forall(__vlibc_byte_same, d, s, cnt): dst[k] == src[k] for every k in [0, cnt)"""
    return pair_eq(d, s, f"offset_of({d})", f"offset_of({d}) + {cnt}", F)


def is_row(d, valexpr, cnt, F=F):
    return (f"forall k: Int :: {{ loc(block_of({d}), k) }} ((offset_of({d}) <= k) && (k < (offset_of({d}) + {cnt}))) ==> "
            f"({cell(d)}.v_{F} == {valexpr})")


class Atom:
    def __init__(self, p, v, cnt, kind, amt, kl, F=F, must_init=False):
        self.p, self.v, self.cnt, self.kind, self.amt, self.kl, self.F = p, v, cnt, kind, amt, kl, F
        self.must_init = must_init

    def req_perm(self):
        """a must_init atom's requires: the flag row and the range row are one implication (decision 0042)"""
        rows = self.perm()
        if self.must_init:
            p, c, F = self.p, self.cnt, self.F
            rows = rows[:2] + [qr(p, c, f"({cell(p)}.d_{F} ==> (({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi})))"), rows[4]]
        return rows

    def req_rows(self):
        return self.pure() + self.req_perm()

    def pure(self):
        return range_rows_pure(self.p, self.cnt)

    def perm(self):
        if self.kind == "r":
            return range_rows_perm(self.p, self.cnt, self.F, self.amt)
        return range_rows_perm(self.p, self.cnt, self.F, None, self.amt)

    def rows(self):
        return self.pure() + self.perm()

    def entry_asserts(self):
        p, c, F = self.p, self.cnt, self.F
        a = f", {self.amt}" if self.kind == "r" else ""
        return ["assert " + qr(p, c, f"acc({cell(p)}.v_{F}{a})"), "assert " + qr(p, c, f"acc({cell(p)}.d_{F}{a})")]

    def frame_inv(self, other=None):
        p, c, F = self.p, self.cnt, self.F
        a = f", {self.amt}" if self.kind == "r" else ""
        out = []
        if other is None:
            out.append(f"invariant ({p} != null) ==> acc(lvloc(block_of({p})).lv, {self.kl})")
        else:
            out.append(f"invariant (({p} != null) && (({other.p} != null) ==> (lvloc(block_of({p})) != lvloc(block_of({other.p}))))) ==> acc(lvloc(block_of({p})).lv, {self.kl})")
        out.append("invariant " + qr(p, c, f"acc({cell(p)}.v_{F}{a})"))
        out.append("invariant " + qr(p, c, f"acc({cell(p)}.d_{F}{a})"))
        out.append(f"invariant forall k: Int :: {{ loc(block_of({p}), k) }} (((offset_of({p}) <= k) && (k < (offset_of({p}) + {c}))) && old[lh_0]({cell(p)}.d_{F})) ==> {cell(p)}.d_{F}")
        out.append(f"invariant forall k: Int :: {{ loc(block_of({p}), k) }} (((offset_of({p}) <= k) && (k < (offset_of({p}) + {c}))) && {cell(p)}.d_{F}) ==> (({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))")
        if self.kind == "r":
            out.append("invariant " + qr(p, c, f"({cell(p)}.v_{F} == old[lh_0]({cell(p)}.v_{F}))"))
        return out

    def back_edge(self, other=None):
        p, c, F = self.p, self.cnt, self.F
        a = f", {self.amt}" if self.kind == "r" else ""
        out = []
        if other is None:
            out.append(f"assert ({p} != null) ==> (!(perm(lvloc(block_of({p})).lv) < {self.kl}))")
        else:
            out.append(f"assert (({p} != null) && (({other.p} != null) ==> (lvloc(block_of({p})) != lvloc(block_of({other.p}))))) ==> (!(perm(lvloc(block_of({p})).lv) < {self.kl}))")
        out += self.entry_asserts()
        return out

    def ret_rows(self, other=None):
        p, c, F = self.p, self.cnt, self.F
        a = f", {self.amt}" if self.kind == "r" else ""
        out = self.entry_asserts()
        out.append(f"assert ((({p} != null) && {wfn_inner(p)}) && (0 <= {c})) && ((offset_of({p}) + {c}) <= len(block_of({p})))")
        out.append("assert " + qr(p, c, f"{cell(p)}.d_{F}"))
        out.append("assert " + qr(p, c, f"(({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))"))
        if other is None:
            out.append(f"assert perm(lvloc(block_of({p})).lv) >= {self.amt}")
        else:
            out.append(f"assert perm(lvloc(block_of({p})).lv) >= ({self.amt} + ((lvloc(block_of({p})) == lvloc(block_of({other.p}))) ? {other.amt} : none))")
        return out

    def keep_init(self, other=None):
        return f"{self.kl} := perm(lvloc(block_of({self.p})).lv)"


def read_rows(v, idx, F=F):
    c = f"loc(block_of({v}), offset_of({v}) + {idx})"
    return [f"assert {v} != null",
            f"assert ({v} != null) ==> (perm(lvloc(block_of({v})).lv) > none)",
            f"assert !(((offset_of({v}) + {idx}) < 0) || (len(block_of({v})) <= (offset_of({v}) + {idx})))",
            f"assert perm({c}.v_{F}) > none", f"assert {c}.d_{F}"]


def fn_text(comment, sig, req, ens, body):
    return [comment] + fn_lines(sig, req, ens, "decreases", body)


def helpers():
    """the recursive helper in the shape of a `pf_` function (record 0062 item 6: minimal shape, wildcard reads) and its lemma"""
    A, B, I, N = "p_a__0", "p_b__1", "p_i__2", "p_n__3"
    cnt = N
    out = ["// C/C++ function `__vlibc_bytes_equal` (a `pure` function, record 0062; recursive from the front, measure n - i)",
           f"function pf___vlibc_bytes_equal__0({A}: Ref, {B}: Ref, {I}: Int, {N}: Int): Bool"]
    reqs = [f"(0 <= {I}) && ({I} <= {SIZE_MAX})", f"(0 <= {N}) && ({N} <= {SIZE_MAX})", wfn(A), wfn(B), f"{I} <= {N}"]
    for p in (A, B):
        reqs += range_rows_pure(p, cnt)
        reqs += [qr(p, cnt, f"acc({cell(p)}.v_{F}, wildcard)"),
                 qr(p, cnt, f"(({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))")]
    out += [f"  requires {r}" for r in reqs]
    out.append(f"  decreases {N} - {I}")
    out.append("{")
    out.append(f"  ({I} == {N}) || (({'loc(block_of(%s), offset_of(%s) + %s)' % (A, A, I)}.v_{F} == {'loc(block_of(%s), offset_of(%s) + %s)' % (B, B, I)}.v_{F}) && pf___vlibc_bytes_equal__0({A}, {B}, {I} + 1, {N}))")
    out.append("}")
    return out


def lemma(mut=None):
    """lemma bytes_equal_iff(a, b, i, n): requires reads of both ranges, i <= n; ensures bytes_equal(a, b, i, n) iff every k in [i, n) has a[k] == b[k]
       (record 0074 item 16's form: a Viper method with its body that writes no memory; the recursive call is the induction)"""
    A, B, I, N = "p_a__0", "p_b__1", "p_i__2", "p_n__3"
    A0, A1 = "amt_0", "amt_1"
    aa = Atom(A, "v_a", N, "r", A0, "kl_a")
    bb = Atom(B, "v_b", N, "r", A1, "kl_b")
    req = [f"(0 <= {I}) && ({I} <= {SIZE_MAX})", f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows([A0, A1]) + [wfn(A), wfn(B), f"{I} <= {N}"]
    req += aa.rows() + bb.rows()
    iff = (f"pf___vlibc_bytes_equal__0({A}, {B}, {I}, {N}) == (forall k: Int :: {{ loc(block_of({A}), k) }} ((offset_of({A}) + {I} <= k) && (k < (offset_of({A}) + {N}))) ==> "
           f"(loc(block_of({A}), k).v_{F} == loc(block_of({B}), offset_of({B}) + (k - offset_of({A}))).v_{F}))")
    ens = aa.rows() + bb.rows() + [iff]
    body = [f"if ({I} < {N}) {{",
            f"  f_lemma_bytes_equal_iff__1({A}, {B}, {I} + 1, {N}, {A0}, {A1})",
            "}"]
    sig = f"method f_lemma_bytes_equal_iff__1({A}: Ref, {B}: Ref, {I}: Int, {N}: Int, {A0}: Perm, {A1}: Perm)"
    ensfull = ens
    return fn_text("// C/C++ function `bytes_equal_iff` (a lemma, record 0074 item 16: its body is the induction; nothing here assumes it)", sig, req, ensfull, body).__add__([]) if mut is None else None


if __name__ == "__main__":
    print("lib only")


def lemma_eq_all():
    """lemma bytes_equal_all(a, b, i, n): every k in [i, n) has a[k] == b[k]  ==>  __vlibc_bytes_equal(a, b, i, n)   (item 16's form: induction by the recursive call)"""
    A, B, I, N = "p_a__0", "p_b__1", "p_i__2", "p_n__3"
    A0, A1 = "amt_0", "amt_1"
    aa = Atom(A, "v_a", N, "r", A0, "kl_a")
    bb = Atom(B, "v_b", N, "r", A1, "kl_b")
    req = [f"(0 <= {I}) && ({I} <= {SIZE_MAX})", f"(0 <= {N}) && ({N} <= {SIZE_MAX})"] + amount_rows([A0, A1]) + [wfn(A), wfn(B), f"{I} <= {N}"]
    req += aa.rows() + bb.rows()
    req.append(pair_eq(A, B, f"offset_of({A}) + {I}", f"offset_of({A}) + {N}"))
    ens = aa.rows() + bb.rows() + [f"pf___vlibc_bytes_equal__0({A}, {B}, {I}, {N})"]
    body = [f"if ({I} < {N}) {{", f"  f_lemma_bytes_equal_all__1({A}, {B}, {I} + 1, {N}, {A0} / 2, {A1} / 2)", "}"]
    sig = f"method f_lemma_bytes_equal_all__1({A}: Ref, {B}: Ref, {I}: Int, {N}: Int, {A0}: Perm, {A1}: Perm)"
    return fn_lines(sig, req, ens, f"decreases {N} - {I}", body)


def lemma_differ():
    """lemma bytes_differ(a, b, i, n, j): i <= j < n and a[j] != b[j]  ==>  !__vlibc_bytes_equal(a, b, i, n)"""
    A, B, I, N, J = "p_a__0", "p_b__1", "p_i__2", "p_n__3", "p_j__4"
    A0, A1 = "amt_0", "amt_1"
    aa = Atom(A, "v_a", N, "r", A0, "kl_a")
    bb = Atom(B, "v_b", N, "r", A1, "kl_b")
    req = [f"(0 <= {I}) && ({I} <= {SIZE_MAX})", f"(0 <= {N}) && ({N} <= {SIZE_MAX})", f"(0 <= {J}) && ({J} <= {SIZE_MAX})"] + amount_rows([A0, A1]) + [wfn(A), wfn(B), f"{I} <= {J}", f"{J} < {N}"]
    req += aa.rows() + bb.rows()
    req.append(f"loc(block_of({A}), offset_of({A}) + {J}).v_{F} != loc(block_of({B}), offset_of({B}) + {J}).v_{F}")
    ens = aa.rows() + bb.rows() + [f"!pf___vlibc_bytes_equal__0({A}, {B}, {I}, {N})"]
    body = [f"if ({I} < {J}) {{", f"  f_lemma_bytes_differ__2({A}, {B}, {I} + 1, {N}, {J}, {A0} / 2, {A1} / 2)", "}"]
    sig = f"method f_lemma_bytes_differ__2({A}: Ref, {B}: Ref, {I}: Int, {N}: Int, {J}: Int, {A0}: Perm, {A1}: Perm)"
    return fn_lines(sig, req, ens, f"decreases {N} - {I}", body)


def prog(name, head, methods, with_helpers=True, extra_top=()):
    lines = [f"// expect: verified"] + head + ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += fields([F]) + [""] + block_dom() + [""]
    if with_helpers:
        lines += helpers() + [""]
    for m in methods:
        lines += m + [""]
    path = os.path.join(OUT, name + ".vpr")
    open(path, "w").write("\n".join(lines).rstrip("\n") + "\n")
    return path


def helpers_ens():
    """the same helper with its own two-way ensures (what its recursion proves by induction): result iff every k in [i, n) has a[k] == b[k]"""
    A, B, I, N = "p_a__0", "p_b__1", "p_i__2", "p_n__3"
    h = helpers()
    k = max(i for i, l in enumerate(h) if l.strip().startswith("decreases"))
    fa = pair_eq(A, B, f"offset_of({A}) + {I}", f"offset_of({A}) + {N}")
    return h[:k] + [f"  ensures result ==> ({fa})", f"  ensures ({fa}) ==> result"] + h[k:]
