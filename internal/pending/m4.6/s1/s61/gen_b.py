#!/usr/bin/env python3
"""Spike S61 (b): read-only static storage (string literals and const tables) in emitted form."""
import os
import sys
from lib import *
import gen_a
from gen_a import ret_rows_read

OUT = gen_a.OUT
F = "schar"
lo, hi = CHAR[F]


def sg(b):
    """a plain char byte as the signed cell value (plain char is signed on every supported target; EDG's IL holds the byte 0 .. 255)"""
    return b - 256 if b >= 128 else b


def lit(k):
    return f"LIT_{k}()"


def lit_facts(k, n1):
    L = lit(k)
    return (f"(({L} == loc(block_of({L}), offset_of({L}))) && (0 <= offset_of({L}))) && "
            f"(((offset_of({L}) + {n1}) <= len(block_of({L}))) && (lvloc(block_of({L})) == loc(block_of({L}), (-2))))")


def share(nl):
    return f"write / {nl + 1}"


def lit_atom(k, data, nl, quant_nonzero=False):
    """the implicit read atom of literal block k (bytes + terminator), held at write / (L + 1) (record 0075 items 8, 9)"""
    L = lit(k)
    n1 = len(data) + 1
    sh = share(nl)
    rows = []
    rows.append(qr(L, n1, f"acc({cell(L)}.v_{F}, {sh})"))
    rows.append(qr(L, n1, f"acc({cell(L)}.d_{F}, {sh})"))
    rows.append(qr(L, n1, f"{cell(L)}.d_{F}"))
    for j, b in enumerate(data + [0]):
        rows.append(f"{cell(L, f'offset_of({L}) + {j}')}.v_{F} == {lo_s(sg(b))}")
    if quant_nonzero:
        rows.append(qr(L, len(data), f"{cell(L)}.v_{F} != 0"))
    rows.append(f"acc(lvloc(block_of({L})).lv, {sh})")
    return rows


def lit_facts_all(lits):
    return [lit_facts(k, len(d) + 1) for k, d in lits]


def program_start(lits, tables=()):
    nl = len(lits)
    out = ["// cerastes:trusted-contract program start: every global, `static` local and literal block holds its initial value, the literal blocks and the read-only tables at a share that is never `write` (decision 0041 item 4; record 0075 items 8 and 11); the pure facts first",
           "method program_start()"]
    for f in lit_facts_all(lits):
        out.append(f"  ensures {f}")
    for t in tables:
        out.append(f"  ensures {t['facts']}")
    for k, d in lits:
        for r in lit_atom(k, d, nl, QNZ):
            out.append(f"  ensures {r}")
    for t in tables:
        for r in t["rows"]:
            out.append(f"  ensures {r}")
    out.append("  decreases _")
    return out


def holder_rows(lits, tables=()):
    """the requires and ensures rows an implicit-atom holder carries (the facts first, then the atoms)"""
    nl = len(lits)
    facts = lit_facts_all(lits) + [t["facts"] for t in tables]
    atoms = []
    for k, d in lits:
        atoms += lit_atom(k, d, nl, QNZ)
    for t in tables:
        atoms += t["rows"]
    return facts, atoms


QNZ = False


def at_call_rows(lits, tables=()):
    """explicit rows before a call of an implicit-atom holder: the shares are held (permission)"""
    nl = len(lits)
    out = []
    sh = share(nl)
    for k, d in lits:
        L = lit(k)
        n1 = len(d) + 1
        out.append("assert " + qr(L, n1, f"acc({cell(L)}.v_{F}, {sh})"))
        out.append("assert " + qr(L, n1, f"acc({cell(L)}.d_{F}, {sh})"))
        out.append(f"assert perm(lvloc(block_of({L})).lv) >= {sh}")
    for t in tables:
        out += t["call_rows"]
    return out


def method(name, ident, sig_extra, lits, body, ens_extra, req_extra=(), tables=(), ret_type=True, ghost_ok=True):
    facts, atoms = holder_rows(lits, tables)
    req = facts + list(req_extra) + atoms
    ens = ([f"(0 <= res) && (res <= {SIZE_MAX})"] if ret_type else []) + atoms + list(ens_extra)
    sig = f"method f_{name}__{ident}({sig_extra}){' returns (res: Int)' if ret_type else ''}"
    return fn_lines(sig, req, ens, "decreases", body)


def strlen_callee():
    return gen_a.strlen_method(F)


def mk_g(lits, k, data, mut=None):
    """size_t g(void) ensures r == len { const char *p = "..."; CERASTES_CHECK(p[1] == data[1]); return strlen(p); }   (items 8, 9, 10, 6 (i))"""
    L = lit(k)
    n = len(data)
    nl = len(lits)
    PV = "v_p__0"
    body = ["var v_p__0: Ref", "var t__0: Ref", "var t__1: Int", "var t__2: Perm", "var t__3: Int",
            f"{PV} := {L}",
            f"assert {PV} != null",
            f"assert ({PV} != null) ==> ((perm(lvloc(block_of({PV})).lv) > none) || (lvloc(block_of({PV})) == lvloc(block_of({L}))))",
            f"assert !(((offset_of({PV}) + 1) < 0) || (len(block_of({PV})) <= (offset_of({PV}) + 1)))",
            f"assert perm(loc(block_of({PV}), offset_of({PV}) + 1).v_{F}) > none",
            f"assert loc(block_of({PV}), offset_of({PV}) + 1).d_{F}",
            f"assert ((loc(block_of({PV}), offset_of({PV}) + 1).v_{F} == {lo_s(sg(data[1]))}) ? 1 : 0) != 0",
            f"t__0 := {PV}", f"t__1 := {n}"]
    body += call_rows("t__0", "t__1", F, "t__2")
    body += ["t__3 := f_strlen__0(t__0, t__1, t__2)", "res := t__3"]
    # return rows: the implicit atom's ensures is held again (its cells and shares are the entry's)
    facts, atoms = holder_rows(lits)
    body += at_call_rows(lits)
    if mut == "wronglen":
        body.append(f"assert ((res == {n - 1}) ? 1 : 0) != 0")
    body.append(f"assert ((res == {n}) ? 1 : 0) != 0")
    body += ["goto l_end", "assert false", "label l_end"]
    return method("g", 1, "", lits, body, [f"((res == {n}) ? 1 : 0) != 0"])


def mk_h(lits, k, data, claim="pos", mut=None):
    """int h(size_t i) requires i < len ensures r > 0 { return "..."[i]; }   (item 10: subscripted, with the bound row)"""
    L = lit(k)
    n = len(data)
    PI = "p_i__0"
    PV = "v_p__1"
    bound = n if mut != "bound_loose" else n + 1
    body = ["var v_i__0: Int", "var v_p__1: Ref",
            f"v_i__0 := {PI}", f"{PV} := {L}",
            f"assert (0 <= v_i__0) && (v_i__0 < {n + 1})",
            f"assert {PV} != null",
            f"assert ({PV} != null) ==> ((perm(lvloc(block_of({PV})).lv) > none) || (lvloc(block_of({PV})) == lvloc(block_of({L}))))",
            f"assert !(((offset_of({PV}) + v_i__0) < 0) || (len(block_of({PV})) <= (offset_of({PV}) + v_i__0)))",
            f"assert perm(loc(block_of({PV}), offset_of({PV}) + v_i__0).v_{F}) > none",
            f"assert loc(block_of({PV}), offset_of({PV}) + v_i__0).d_{F}",
            f"res := loc(block_of({PV}), offset_of({PV}) + v_i__0).v_{F}"]
    body += at_call_rows(lits)
    body.append("assert ((res > 0) ? 1 : 0) != 0")
    body += ["goto l_end", "assert false", "label l_end"]
    facts, atoms = holder_rows(lits)
    req = facts + [f"(0 <= {PI}) && ({PI} <= {SIZE_MAX})"] + [f"(({PI} < {bound}) ? 1 : 0) != 0"] + atoms
    ens = [f"((-128) <= res) && (res <= 127)"] + atoms + ["((res > 0) ? 1 : 0) != 0"]
    return fn_lines(f"method f_h__4({PI}: Int) returns (res: Int)", req, ens, "decreases", body)


def mk_f(lits, n, mut=None):
    body = ["var t__0: Int"]
    body += at_call_rows(lits)
    body += ["t__0 := f_g__1()", "res := t__0"]
    body += at_call_rows(lits)
    body.append(f"assert ((res == {n}) ? 1 : 0) != 0")
    body += ["goto l_end", "assert false", "label l_end"]
    return method("f", 2, "", lits, body, [f"((res == {n}) ? 1 : 0) != 0"])


def mk_main(lits, n, tables=(), mut=None, extra=()):
    body = ["var t__0: Int", "program_start()"]
    body += at_call_rows(lits, tables)
    body += ["t__0 := f_f__2()"]
    body.append(f"assert ((t__0 == {n}) ? 1 : 0) != 0")
    body.append("res := 0")
    body += list(extra)
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    return fn_lines("method f_main__3() returns (res: Int)", [], [f"((-2147483648) <= res) && (res <= 2147483647)"], "decreases", body)


def prog(name, lits, methods, header, tables=(), fz=False, extra_prelude=()):
    lines = [f"// expect: verified"]
    lines += header
    lines += ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += fields([F, "sint"] if any(t.get("int") for t in tables) else [F]) if False else fields_for(tables)
    lines.append("")
    dom_fns = [f"function LIT_{k}(): Ref" for k, d in lits]
    dom_fns += [t["dom"] for t in tables]
    lines += block_dom(dom_fns)
    lines.append("")
    lines += program_start(lits, tables)
    lines.append("")
    lines += str_fz(F) if fz else []
    if fz:
        lines.append("")
    for m in methods:
        lines += m
        lines.append("")
    path = os.path.join(OUT, name + ".vpr")
    with open(path, "w") as f:
        f.write("\n".join(lines).rstrip("\n") + "\n")
    return path


def fields_for(tables):
    fs = [F]
    out = fields(fs)
    for t in tables:
        if t.get("int"):
            out.insert(len(out) - 1, "field v_int: Int")
            out.insert(len(out) - 1, "field d_int: Bool")
            break
    return out


def hello_bytes(n):
    if n == 13:
        return [ord(c) for c in "Hello, world!"]
    return [97 + (i % 26) for i in range(n)]


H = gen_a.H


def chain(name, n, mut=None, header=None, with_h=False, data=None):
    data = data or hello_bytes(n)
    lits = [(1, data)]
    ms = [strlen_callee(), mk_g(lits, 1, data, mut), mk_f(lits, n, mut), mk_main(lits, n, mut=mut)]
    if with_h:
        ms.insert(1, mk_h(lits, 1, data, mut=mut))
    prog(name, lits, ms, header or H([f"S61 (b) item 8's literal block through main -> f -> g: `\"{bytes(data).decode()}\"` ({n} bytes + terminator) as LIT_1, a pointer constant at an unknown offset of an unknown static block (a domain function without an axiom, its pure facts a hypothesis of every holder and an ensures of program_start), held by main from program_start, f and g at `write / 2` of each cell and of its liveness with the {n + 1} byte rows; g reads its element 1 and calls strlen on it (item 6 (i): ghost argument {n}). Verifies."]),
         fz=False)


def mk_pq(lits, mut=None):
    """void pq(void) { const char *p = "abc"; const char *q = "bc"; reads of both; CERASTES_CHECK(p + 1 == q) / (p + 1 != q) / a write }"""
    nl = len(lits)
    (k1, d1), (k2, d2) = lits
    L1, L2 = lit(k1), lit(k2)
    body = ["var v_p__0: Ref", "var v_q__1: Ref", "var t__0: Ref", f"v_p__0 := {L1}", f"v_q__1 := {L2}"]

    def read(v, idx, byte):
        c = f"loc(block_of({v}), offset_of({v}) + {idx})"
        return [f"assert {v} != null",
                f"assert ({v} != null) ==> ((perm(lvloc(block_of({v})).lv) > none) || (lvloc(block_of({v})) == lvloc(block_of({L1}))) || (lvloc(block_of({v})) == lvloc(block_of({L2}))))",
                f"assert !(((offset_of({v}) + {idx}) < 0) || (len(block_of({v})) <= (offset_of({v}) + {idx})))",
                f"assert perm({c}.v_{F}) > none", f"assert {c}.d_{F}",
                f"assert (({c}.v_{F} == {byte}) ? 1 : 0) != 0"]
    body += read("v_p__0", 0, d1[0]) + read("v_q__1", 0, d2[0]) + read("v_p__0", 1, d1[1])
    if mut in ("eq", "ne"):
        body += ["assert !(((offset_of(v_p__0) + 1) < 0) || (len(block_of(v_p__0)) < (offset_of(v_p__0) + 1)))",
                 "assert (v_p__0 != null) ==> ((perm(lvloc(block_of(v_p__0)).lv) > none) || (lvloc(block_of(v_p__0)) == lvloc(block_of(%s)) || lvloc(block_of(v_p__0)) == lvloc(block_of(%s))))" % (L1, L2),
                 "assert (v_q__1 != null) ==> ((perm(lvloc(block_of(v_q__1)).lv) > none) || (lvloc(block_of(v_q__1)) == lvloc(block_of(%s)) || lvloc(block_of(v_q__1)) == lvloc(block_of(%s))))" % (L1, L2)]
        if mut == "eq":
            body.append("assert (loc(block_of(v_p__0), offset_of(v_p__0) + 1) == v_q__1)")
        else:
            body.append("assert (loc(block_of(v_p__0), offset_of(v_p__0) + 1) != v_q__1)")
    if mut == "write":
        body += ["assert v_p__0 != null",
                 f"assert !(((offset_of(v_p__0) + 0) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + 0)))",
                 "t__0 := loc(block_of(v_p__0), offset_of(v_p__0) + 0)",
                 f"assert !((perm(t__0.v_{F}) != write) || (perm(t__0.d_{F}) != write))",
                 f"t__0.v_{F} := 120", f"t__0.d_{F} := true"]
    body += at_call_rows(lits)
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    return method("pq", 1, "", lits, body, [], ret_type=False)


def mk_main_pq(lits, mut=None):
    body = ["program_start()"] + at_call_rows(lits) + ["f_pq__1()", "res := 0", "goto l_end", "assert false", "label l_end"]
    return fn_lines("method f_main__2() returns (res: Int)", [], ["((-2147483648) <= res) && (res <= 2147483647)"], "decreases", body)


def overlap(name, mut, header):
    lits = [(1, [97, 98, 99]), (2, [98, 99])]
    prog(name, lits, [mk_pq(lits, mut), mk_main_pq(lits)], header)


def const_table(gid, vals):
    n = len(vals)
    G = f"GB_{gid}()"
    sh = "write / 2"
    facts = f"(len({G}) == {n}) && (lvloc({G}) == loc({G}, (-2)))"
    rows = [f"forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < {n})) ==> acc(loc({G}, k).v_int, {sh})",
            f"forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < {n})) ==> acc(loc({G}, k).d_int, {sh})",
            f"forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < {n})) ==> loc({G}, k).d_int"]
    rows += [f"loc({G}, {i}).v_int == {v}" for i, v in enumerate(vals)]
    rows.append(f"acc(lvloc({G}).lv, {sh})")
    call_rows = [f"assert forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < {n})) ==> acc(loc({G}, k).v_int, {sh})",
                 f"assert forall k: Int :: {{ loc({G}, k) }} ((0 <= k) && (k < {n})) ==> acc(loc({G}, k).d_int, {sh})",
                 f"assert perm(lvloc({G}).lv) >= {sh}"]
    return {"facts": facts, "rows": rows, "dom": f"unique function GB_{gid}(): Block", "call_rows": call_rows,
            "int": True, "G": G, "vals": vals}


def mk_get(tbl, claim_lo, claim_hi, mut=None):
    """int get(size_t i) requires i < n ensures lo <= r && r <= hi { return T[i]; }   T a `static const int` table (item 11 (b))"""
    G = tbl["G"]
    n = len(tbl["vals"])
    PI = "p_i__0"
    body = ["var v_i__0: Int", "var ga_T__0: Ref", f"v_i__0 := {PI}", f"ga_T__0 := loc({G}, 0)",
            f"assert !(((offset_of(ga_T__0) + v_i__0) < 0) || (len(block_of(ga_T__0)) <= (offset_of(ga_T__0) + v_i__0)))",
            "assert perm(loc(block_of(ga_T__0), offset_of(ga_T__0) + v_i__0).v_int) > none",
            "assert loc(block_of(ga_T__0), offset_of(ga_T__0) + v_i__0).d_int",
            "res := loc(block_of(ga_T__0), offset_of(ga_T__0) + v_i__0).v_int"]
    body += tbl["call_rows"]
    body.append(f"assert ((({claim_lo} <= res) && (res <= {claim_hi})) ? 1 : 0) != 0")
    body += ["goto l_end", "assert false", "label l_end"]
    bound = n if mut != "loose" else n + 1
    req = [tbl["facts"], f"(0 <= {PI}) && ({PI} <= {SIZE_MAX})", f"(({PI} < {bound}) ? 1 : 0) != 0"] + tbl["rows"]
    ens = ["((-2147483648) <= res) && (res <= 2147483647)"] + tbl["rows"] + [f"((({claim_lo} <= res) && (res <= {claim_hi})) ? 1 : 0) != 0"]
    return fn_lines(f"method f_get__1({PI}: Int) returns (res: Int)", req, ens, "decreases", body)


def table_prog(name, vals, claim_lo, claim_hi, mut, header):
    tbl = const_table("T__0", vals)
    get = mk_get(tbl, claim_lo, claim_hi, mut)
    mainb = ["var t__0: Int", "program_start()"] + tbl["call_rows"] + ["t__0 := f_get__1(3)",
             f"assert (((1 <= t__0) && (t__0 <= 9)) ? 1 : 0) != 0", "res := 0"]
    if mut == "vacuity":
        mainb.append("assert false")
    mainb += ["goto l_end", "assert false", "label l_end"]
    main = fn_lines("method f_main__2() returns (res: Int)", [], ["((-2147483648) <= res) && (res <= 2147483647)"], "decreases", mainb)
    prog(name, [], [get, main], header, tables=[tbl])


if __name__ == "__main__":
    which = sys.argv[1:]
    if not which or "chain" in which:
        chain("s61_b_chain", 13)
        chain("s61_b_chain_vacuity_fail", 13, "vacuity", H(["S61 (b) vacuity twin of s61_b_chain.vpr: `assert false` at the end of main must fail."]))
        chain("s61_b_chain_wronglen_fail", 13, "wronglen", H(["S61 (b) twin of s61_b_chain.vpr: g checks that the length of the literal is 12: the check fails."]))
    if "h" in which:
        chain("s61_b_index", 13, with_h=True, header=H(["S61 (b) a literal subscripted at a variable index (item 10): `int h(size_t i) requires i < 13 ensures r > 0 { return \"Hello, world!\"[i]; }` beside the chain of s61_b_chain.vpr; the bound row `0 <= i && i < 14` before the read. Whether the individual byte rows give `r > 0` is the measurement."]))
    if "zero" in which:
        d = hello_bytes(13)
        d[5] = 0
        chain("s61_b_chain_embedded_zero_fail", 13, header=H(["S61 (b) twin of s61_b_chain.vpr: the literal has an embedded zero (\"Hello\\0 world!\" as 13 bytes + terminator): g still passes ghost length 13, so the non-zero row `no cell below sl is 0` at the call fails."]), data=d)
        d = hello_bytes(64)
        d[40] = 0
        chain("s61_b_scale64_zero_fail", 64, header=H(["S61 (b) twin of s61_b_scale64.vpr: a zero at byte 40: the non-zero row at the strlen call fails."]), data=d)
    if "high" in which:
        chain("s61_b_highbyte", 6, header=H(["S61 (b) a literal with bytes >= 128 (\"\\xc3\\xa9ca\\x66\\xe9\", 6 bytes + terminator): plain char is unsigned in EDG's IL (the byte is 0 .. 255) and signed in the cell (-128 .. 127): the value rows map the byte b >= 128 to b - 256 (195 -> -61, 169 -> -87, 233 -> -23); g reads element 1 (-87 in the cell) and calls strlen (ghost 6). Verifies."]), data=[195, 169, 99, 97, 102, 233])
        chain("s61_b_highbyte_vacuity_fail", 6, "vacuity", header=H(["S61 (b) vacuity twin of s61_b_highbyte.vpr."]), data=[195, 169, 99, 97, 102, 233])
    if "idxtw" in which:
        chain("s61_b_index_loose_fail", 13, "bound_loose", H(["S61 (b) twin of s61_b_index.vpr: `requires i < 14` lets i name the terminator, whose value is 0: `ensures r > 0` fails."]), with_h=True)
    if "overlap" in which:
        overlap("s61_b_overlap", None, H(["S61 (b) \"abc\" beside \"bc\" (two literal blocks, `program_start` hands `write / 3` of each cell of each): both are read (their bytes known), and nothing is proved about `p + 1 == q`. Verifies."]))
        overlap("s61_b_overlap_eq_fail", "eq", H(["S61 (b) `CERASTES_CHECK(p + 1 == q)` for p = \"abc\", q = \"bc\": must FAIL (the two literals may or may not share storage; C23 6.4.5)."]))
        overlap("s61_b_overlap_ne_fail", "ne", H(["S61 (b) `CERASTES_CHECK(p + 1 != q)` for p = \"abc\", q = \"bc\": must FAIL (the two literals may share storage)."]))
        overlap("s61_b_overlap_vacuity_fail", "vacuity", H(["S61 (b) vacuity twin of s61_b_overlap.vpr: `assert false` at the end of `pq` must fail."]))
        overlap("s61_b_write_fail", "write", H(["S61 (b) a write through a string literal `p[0] = 'x'`: the row \"holds `write`\" fails (the holder has `write / 3`: category permission)."]))
    if "table" in which:
        table_prog("s61_b_table", [3, 1, 4, 1, 5, 9, 2, 6], 1, 9, None, H(["S61 (b) item 11 (b): `static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};` as a read-only block GB_T__0 held at `write / 2` from `program_start`, with the 8 value rows; `get(i)` (requires i < 8) returns T[i] at a variable index and ensures `1 <= r <= 9`; main checks 1 <= get(3) <= 9. Verifies."]))
        table_prog("s61_b_table_vacuity_fail", [3, 1, 4, 1, 5, 9, 2, 6], 1, 9, "vacuity", H(["S61 (b) vacuity twin of s61_b_table.vpr: `assert false` at the end of main must fail."]))
        table_prog("s61_b_table_loose_fail", [3, 1, 4, 1, 5, 9, 2, 6], 1, 9, "loose", H(["S61 (b) twin of s61_b_table.vpr: `requires i < 9` reads T[8], a cell the block does not hold: the read's permission row fails."]))
        table_prog("s61_b_table_claim_fail", [3, 1, 4, 1, 5, 9, 2, 6], 2, 9, None, H(["S61 (b) twin of s61_b_table.vpr: `ensures 2 <= r` is false for T[1] == 1: the row fails."]))
    if "scale" in which:
        for n in (16, 64, 256):
            chain(f"s61_b_scale{n}", n)
    print("ok")
