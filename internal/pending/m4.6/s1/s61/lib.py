#!/usr/bin/env python3
"""Text builders in cerastes's emitted style for the S61 fixtures (hand-emitted; see each fixture's header).

Everything here prints the shapes of the OLD binary's emitted Viper for range atoms (read at an amount `amt_N`, owned
at none), with the string atom's ghost count `sl_<p>` in place of a range count.  Names follow the emitter:
parameter `p_<name>__<k>`, local `v_<name>__<k>`, temporary `t__<k>`, loop-keep local `kl_<param>__<k>`.
"""

SIZE_MAX = "18446744073709551615"

# character cell types: field suffix, range
CHAR = {"schar": (-128, 127), "uchar": (0, 255)}


def lo_s(v):
    return f"({v})" if v < 0 else str(v)


def wfn(p):
    return (f"({p} == null) || ((({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p}))) "
            f"&& (offset_of({p}) <= len(block_of({p}))))")


def qr(p, cnt, body, k="k"):
    """quantified row over the cells [offset_of(p), offset_of(p) + cnt)"""
    return (f"forall {k}: Int :: {{ loc(block_of({p}), {k}) }} ((offset_of({p}) <= {k}) && "
            f"({k} < (offset_of({p}) + {cnt}))) ==> {body}")


def cell(p, k="k"):
    return f"loc(block_of({p}), {k})"


def range_rows_pure(p, cnt):
    return [f"{p} != null", wfn(p), f"0 <= {cnt}", f"(offset_of({p}) + {cnt}) <= len(block_of({p}))"]


def range_rows_perm(p, cnt, F, amt=None, lvamt=None):
    """acc rows of both fields, the flag row, the type range row, the liveness row; amt None = full permission of the
    cells; the liveness is at lvamt (default amt): an owned range holds its cells whole and the liveness at a formal amount"""
    lo, hi = CHAR[F]
    a = f", {amt}" if amt else ""
    lvamt = lvamt if lvamt else amt
    la = f", {lvamt}" if lvamt else ""
    return [
        qr(p, cnt, f"acc({cell(p)}.v_{F}{a})"),
        qr(p, cnt, f"acc({cell(p)}.d_{F}{a})"),
        qr(p, cnt, f"{cell(p)}.d_{F}"),
        qr(p, cnt, f"(({lo_s(lo)} <= {cell(p)}.v_{F}) && ({cell(p)}.v_{F} <= {hi}))"),
        f"acc(lvloc(block_of({p})).lv{la})",
    ]


def string_value_rows(p, sl, F):
    """item 3's two value rows: the terminator is 0 and no cell below it is"""
    return [
        f"{cell(p, f'offset_of({p}) + {sl}')}.v_{F} == 0",
        qr(p, sl, f"{cell(p)}.v_{F} != 0"),
    ]


def bound_row(sl):
    """question 589's bound row: sl + 1 <= SIZE_MAX (and 0 <= sl)"""
    return f"(0 <= {sl}) && (({sl} + 1) <= {SIZE_MAX})"


def amount_rows(amts):
    return [f"(none < {a}) && ({a} < write)" for a in amts]


def string_atom(p, sl, F, amt, with_values, with_bound, owned=False):
    """requires (with_values) or ensures rows of the string atom of parameter p; owned: cells whole, liveness at amt"""
    cnt = f"({sl} + 1)"
    rows = []
    if with_bound:
        rows.append(bound_row(sl))
    rows += range_rows_pure(p, cnt)
    rows += range_rows_perm(p, cnt, F, None if owned else amt, amt)
    if with_values:
        rows += string_value_rows(p, sl, F)
    return rows


def lend_amount(t, cnt, F):
    """the amount a call lends (0060 item 6): half the least of the first cell's two permissions and the liveness"""
    c = f"loc(block_of({t}), offset_of({t}))"
    m = f"(perm({c}.v_{F}) < perm({c}.d_{F})) ? perm({c}.v_{F}) : perm({c}.d_{F})"
    return (f"(({cnt} > 0) ? ((({m}) < perm(lvloc(block_of({t})).lv)) ? ({m}) : perm(lvloc(block_of({t})).lv)) "
            f": perm(lvloc(block_of({t})).lv)) / 2")


def call_rows(t, sl, F, amt_var, strvals=True, lend=None):
    """the rows before a call of a string callee on argument temp t with ghost term sl (already in a temp), lending amt_var.
    Returns lines (without indentation).  The ghost's bound row, the range rows of 0060 item 6 over (t, sl + 1), then
    the two value rows."""
    lo, hi = CHAR[F]
    cnt = f"({sl} + 1)"
    L = []
    L.append(f"assert {bound_row(sl)}")
    L.append(f"assert (((({t} != null) && {wfn_inner(t)}) && (0 <= {cnt})) && ((offset_of({t}) + {cnt}) <= len(block_of({t}))))")
    c = f"loc(block_of({t}), offset_of({t}))"
    L.append(f"assert !(({cnt} > 0) && ((perm({c}.v_{F}) == none) || (perm({c}.d_{F}) == none)))")
    L.append(f"assert perm(lvloc(block_of({t})).lv) > none")
    L.append(f"{amt_var} := {lend_amount(t, cnt, F)}")
    L.append(f"assert none < {amt_var}")
    L.append(f"assert {amt_var} < write")
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.v_{F}, {amt_var})"))
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.d_{F}, {amt_var})"))
    L.append("assert " + qr(t, cnt, f"{cell(t)}.d_{F}"))
    L.append("assert " + qr(t, cnt, f"({cell(t)}.d_{F} ==> (({lo_s(lo)} <= {cell(t)}.v_{F}) && ({cell(t)}.v_{F} <= {hi})))"))
    L.append(f"assert perm(lvloc(block_of({t})).lv) >= {amt_var}")
    if strvals:
        for r in string_value_rows(t, sl, F):
            L.append("assert " + r)
    return L


def wfn_inner(p):
    return f"(({p} == null) || ((({p} == loc(block_of({p}), offset_of({p}))) && (0 <= offset_of({p}))) && (offset_of({p}) <= len(block_of({p})))))"


def block_dom(extra_domain_fns=()):
    lines = [
        "// cerastes:domain-ok 0028",
        "domain Block {",
        "  function loc(b: Block, i: Int): Ref",
        "  function len(b: Block): Int",
        "  function block_of(r: Ref): Block",
        "  function offset_of(r: Ref): Int",
        "  function member(r: Ref, k: Int): Block",
        "  function parent_of(b: Block): Ref",
        "  function index_of(b: Block): Int",
        "  function lvloc(b: Block): Ref",
    ]
    for f in extra_domain_fns:
        lines.append("  " + f)
    lines += [
        "  // cerastes:axiom-ok 0033",
        "  axiom loc_inv { forall b: Block, i: Int :: { loc(b, i) } block_of(loc(b, i)) == b && offset_of(loc(b, i)) == i }",
        "  // cerastes:axiom-ok 0034",
        "  axiom loc_nonnull { forall b: Block, i: Int :: { loc(b, i) } loc(b, i) != null }",
        "  // cerastes:axiom-ok 0035",
        "  axiom member_inv { forall r: Ref, k: Int :: { member(r, k) } parent_of(member(r, k)) == r && index_of(member(r, k)) == k }",
        "  // cerastes:axiom-ok 0036",
        "  axiom member_lv { forall r: Ref, k: Int :: { lvloc(member(r, k)) } lvloc(member(r, k)) == lvloc(block_of(r)) }",
        "}",
    ]
    return lines


def fields(fs):
    out = ["// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell"]
    for F in fs:
        out.append(f"field v_{F}: Int")
        out.append(f"field d_{F}: Bool")
    out.append("field lv: Bool")
    return out


def str_fz(F="schar", name="str_fz"):
    lo, hi = CHAR[F]
    return [
        "// the first zero (record 0075 item 7): the least index at or after i below hi whose cell is 0; one fixed text, printed only in a program with a case (iii) call",
        f"function {name}(B: Block, i: Int, hi: Int): Int",
        "  requires (0 <= i) && (i < hi) && (hi <= len(B))",
        f"  requires forall k: Int :: {{ loc(B, k) }} ((i <= k) && (k < hi)) ==> acc(loc(B, k).v_{F}, wildcard)",
        f"  requires exists k: Int :: {{ loc(B, k) }} (i <= k) && (k < hi) && (loc(B, k).v_{F} == 0)",
        "  ensures (i <= result) && (result < hi)",
        f"  ensures loc(B, result).v_{F} == 0",
        f"  ensures forall k: Int :: {{ loc(B, k) }} ((i <= k) && (k < result)) ==> (loc(B, k).v_{F} != 0)",
        "  decreases hi - i",
        "{",
        f"  (loc(B, i).v_{F} == 0) ? i : {name}(B, i + 1, hi)",
        "}",
    ]


def alloc_arr(F):
    lo, hi = CHAR[F]
    return [
        f"// cerastes:trusted-contract allocation of an automatic array of {'signed ' if F == 'schar' else 'unsigned '}char with n elements (n >= 1): a fresh block of n slots, every element uninitialized, the block's liveness token; full permission to both fields of every slot in [0, n) (record 0059 item 3)",
        f"method alloc_arr_{F}(n: Int) returns (r: Ref)",
        "  requires 1 <= n",
        "  ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)",
        "  ensures (lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)",
        f"  ensures forall k: Int :: {{ loc(block_of(r), k) }} ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).v_{F})",
        f"  ensures forall k: Int :: {{ loc(block_of(r), k) }} ((0 <= k) && (k < n)) ==> acc(loc(block_of(r), k).d_{F})",
        f"  ensures forall k: Int :: {{ loc(block_of(r), k) }} ((0 <= k) && (k < n)) ==> (!loc(block_of(r), k).d_{F})",
        "  decreases _",
    ]


def store_const(t, ptr_expr, F, v, idx):
    """one element store of a constant into a local array (the emitted shape of an array initializer's store)"""
    lo, hi = CHAR[F]
    return [
        f"assert !(((offset_of({ptr_expr}) + {idx}) < 0) || (len(block_of({ptr_expr})) <= (offset_of({ptr_expr}) + {idx})))",
        f"assert !(({v} < {lo_s(lo)}) || ({hi} < {v}))",
        f"{t} := loc(block_of({ptr_expr}), offset_of({ptr_expr}) + {idx})",
        f"assert !((perm({t}.v_{F}) != write) || (perm({t}.d_{F}) != write))",
        f"{t}.v_{F} := {v}",
        f"{t}.d_{F} := true",
    ]


def fn_lines(sig, requires, ensures, decreases, body):
    out = [sig]
    out += [f"  requires {r}" for r in requires]
    out += [f"  ensures {e}" for e in ensures]
    out.append(f"  {decreases}")
    out.append("{")
    out += [("  " + l) if l else "" for l in body]
    out.append("}")
    return out


def indent(lines, n):
    pad = " " * n
    return [pad + l if l else l for l in lines]


def write_fixture(path, header, body_lines):
    """header: list of `// ...` lines (the first is the expect line(s)); body: lines"""
    with open(path, "w") as f:
        f.write("\n".join(header + [""] + body_lines) + "\n")


def call_rows_owned(t, sl, F, amt_var, strvals=True):
    """the rows before a call of an owned-string callee (the owned atom: `write` of the cells, the liveness lent at half)"""
    lo, hi = CHAR[F]
    cnt = f"({sl} + 1)"
    L = []
    L.append(f"assert {bound_row(sl)}")
    L.append(f"assert (((({t} != null) && {wfn_inner(t)}) && (0 <= {cnt})) && ((offset_of({t}) + {cnt}) <= len(block_of({t}))))")
    L.append(f"assert perm(lvloc(block_of({t})).lv) > none")
    L.append(f"{amt_var} := perm(lvloc(block_of({t})).lv) / 2")
    L.append(f"assert none < {amt_var}")
    L.append(f"assert {amt_var} < write")
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.v_{F})"))
    L.append("assert " + qr(t, cnt, f"acc({cell(t)}.d_{F})"))
    L.append("assert " + qr(t, cnt, f"{cell(t)}.d_{F}"))
    L.append("assert " + qr(t, cnt, f"({cell(t)}.d_{F} ==> (({lo_s(lo)} <= {cell(t)}.v_{F}) && ({cell(t)}.v_{F} <= {hi})))"))
    L.append(f"assert perm(lvloc(block_of({t})).lv) >= {amt_var}")
    if strvals:
        for r in string_value_rows(t, sl, F):
            L.append("assert " + r)
    return L
