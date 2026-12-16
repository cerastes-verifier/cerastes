#!/usr/bin/env python3
"""Spike S61 (d): a counted character block from calloc(n, 1) (record 0065 items 16 to 19 with a character element and
calloc's zero line), then strlen of it (case (iii) of item 6 over the block's owner).  The trusted views are the
emitted `malloc`/`free` texts of build/m4.6/s1/s61/emit2/heap.vpr (today's build, `(int *)malloc(n * sizeof(int))`),
with v_int -> v_schar and the type range of a plain char."""
import os
import re
import sys
from lib import *
import gen_a
from gen_a import H

OUT = gen_a.OUT
HERE = os.path.dirname(os.path.abspath(__file__))
F = "schar"


def conv(s):
    s = s.replace("v_int", f"v_{F}").replace("d_int", f"d_{F}")
    s = s.replace("(-2147483648)", "(-128)").replace("2147483647", "127")
    s = s.replace("an array of int (4 bytes each)", "an array of plain char (1 byte each)").replace("array of `int`", "array of plain `char`")
    return s


def block(text, start_marker, end_marker):
    i = text.index(start_marker)
    j = text.index(end_marker, i)
    return text[i:j].rstrip("\n").split("\n")


def views():
    t = open(os.path.join(HERE, "emit2", "heap.vpr")).read()
    m = block(t, "// C/C++ function `malloc`", "// C/C++ function `free`")
    f = block(t, "// C/C++ function `free`", "// well-formedness of the contract of C/C++ function `sum`")
    m = [conv(l) for l in m]
    f = [conv(l) for l in f]
    # malloc -> calloc: the name, the reason, and the zero line (one quantified row: flag set and value zero)
    out = []
    for l in m:
        l = l.replace("method f_malloc__2", "method f_calloc__2").replace("C/C++ function `malloc`", "C/C++ function `calloc`")
        l = l.replace("vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6)",
                      "vlibc: calloc returns NULL or the start of a new allocation of nmemb * size bytes, every byte zero (C23 7.24.3.2)")
        out.append(l)
    # insert the zero line before `decreases _`
    k = max(i for i, l in enumerate(out) if l.strip() == "decreases _")
    zero = ("  ensures (!(res == null)) ==> (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> "
            f"(loc(block_of(res), k).d_{F} && (loc(block_of(res), k).v_{F} == 0)))")
    if os.environ.get("S61_NOZERO"):
        zero = None
    if zero:
        out.insert(k, zero)
    return out, f


def caller(mut=None):
    """size_t use(size_t n) requires 1 <= n && n <= 1000 ensures r == 0
       { char *p = (char *)calloc(n, 1); if (p == NULL) return 0; size_t len = strlen(p); free(p); return len; }"""
    PN = "p_n__0"
    L = []
    L += ["var v_n__0: Int", "var v_p__1: Ref", "var v_len__2: Int", "var t__0: Ref", "var t__1: Ref", "var t__2: Int", "var t__3: Perm",
          "var t__4: Int", "var t__5: Ref", "var t__6: Ref", "var t__7: Ref",
          f"v_n__0 := {PN}",
          f"assert !(((v_n__0 * 1) < 0) || ({SIZE_MAX} < (v_n__0 * 1)))",
          "assert 0 <= v_n__0",
          "t__0 := f_calloc__2(v_n__0)",
          "assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)",
          "v_p__1 := t__0",
          "assert (v_p__1 != null) ==> (perm(lvloc(block_of(v_p__1)).lv) > none)",
          "if (((v_p__1 == null) ? 1 : 0) != 0) {",
          "  res := 0",
          "  goto l_end",
          "}"]
    L += ["t__1 := v_p__1",
          f"assert exists k: Int :: {{ loc(block_of(t__1), k) }} (offset_of(t__1) <= k) && (k < len(block_of(t__1))) && (loc(block_of(t__1), k).v_{F} == 0)",
          f"t__2 := str_fz(block_of(t__1), offset_of(t__1), len(block_of(t__1))) - offset_of(t__1)"]
    L += call_rows("t__1", "t__2", F, "t__3")
    L += ["t__4 := f_strlen__0(t__1, t__2, t__3)", "v_len__2 := t__4"]
    L.append(f"assert ((v_len__2 == {0 if mut != 'wrong' else 1}) ? 1 : 0) != 0")
    # free(p): the rows of the deallocation view (decision 0065 item 17)
    PP = "v_p__1"
    cellk = f"loc(block_of(t__X), k)"
    L += [f"assert (!({PP} == null)) ==> ({wfn(PP)})",
          f"assert (!({PP} == null)) ==> (!((perm(loc(block_of({PP}), (-1)).tok) != write) || (!loc(block_of({PP}), (-1)).tok)))",
          f"assert (!({PP} == null)) ==> (offset_of({PP}) == 0)",
          f"assert (!({PP} == null)) ==> (lvloc(block_of({PP})) == loc(block_of({PP}), (-2)))",
          f"assert (!({PP} == null)) ==> (perm(lvloc(block_of({PP})).lv) == write)"]
    for tv, body in (("t__5", f"acc(loc(block_of(t__5), k).v_{F})"), ("t__6", f"acc(loc(block_of(t__6), k).d_{F})")):
        L += [f"if (!({PP} == null)) {{", f"  {tv} := {PP}", "}",
              f"if (!({PP} == null)) {{",
              f"  assert forall k: Int :: {{ loc(block_of({tv}), k) }} ((0 <= k) && (k < len(block_of({tv})))) ==> {body}", "}"]
    L += [f"if (!({PP} == null)) {{", f"  t__7 := {PP}", "}",
          f"assert (!({PP} == null)) ==> (forall k: Int :: {{ loc(block_of(t__7), k) }} ((0 <= k) && (k < len(block_of(t__7)))) ==> (loc(block_of(t__7), k).d_{F} ==> (((-128) <= loc(block_of(t__7), k).v_{F}) && (loc(block_of(t__7), k).v_{F} <= 127))))",
          f"f_free__3({PP})",
          "res := v_len__2"]
    if mut == "vacuity":
        L.append("assert false")
    L += ["goto l_end", "assert false", "label l_end"]
    req = [f"(0 <= {PN}) && ({PN} <= {SIZE_MAX})", f"(((1 <= {PN}) && ({PN} <= 1000)) ? 1 : 0) != 0"]
    ens = [f"(0 <= res) && (res <= {SIZE_MAX})", "((res == 0) ? 1 : 0) != 0"]
    return ["// C/C++ function `use`"] + fn_lines(f"method f_use__4({PN}: Int) returns (res: Int)", req, ens, "decreases", L)


def prog(name, head, mut=None, expect="verified"):
    cal, fre = views()
    lines = [f"// expect: {expect}"] + head + ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += ["// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell",
              f"field v_{F}: Int", f"field d_{F}: Bool", "field tok: Bool", "field lv: Bool", ""]
    lines += block_dom() + [""]
    lines += gen_a.str_fz(F) + [""]
    lines += cal + [""] + fre + [""]
    lines += gen_a.strlen_method(F) + [""]
    lines += caller(mut) + [""]
    open(os.path.join(OUT, name + ".vpr"), "w").write("\n".join(lines).rstrip("\n") + "\n")


if __name__ == "__main__":
    prog("s61_d_calloc_strlen", H(["S61 (d) a counted character block from `calloc(n, 1)` (record 0065's n-slot view with a plain char element: the quantified permissions, the token, the liveness, the type range; calloc adds ONE quantified zero row: flag set and value 0 for every k below n), then `strlen(p)` of it (item 6 (iii) over the block's owner: `str_fz(block, off, len(block)) - off`, the row \"some element is 0\" at the call) and `free(p)`; the result is 0. The trusted views are today's emitted malloc/free with v_int turned into v_schar. Verifies."]))
    prog("s61_d_calloc_strlen_wrong_fail", H(["S61 (d) twin: the check claims strlen == 1 of a zero-filled block: fails."]), "wrong")
    prog("s61_d_calloc_strlen_vacuity_fail", H(["S61 (d) vacuity twin: `assert false` at the end of `use`."]), "vacuity")
    os.environ["S61_NOZERO"] = "1"
    prog("s61_d_malloc_strlen_fail", H(["S61 (d) twin: the block without calloc's zero line (a malloc's view: contents indeterminate, flags unknown): the row \"some element of the block is 0\" at the strlen call fails."]))
    del os.environ["S61_NOZERO"]
    print("ok")
