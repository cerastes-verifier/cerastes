#!/usr/bin/env python3
"""Spike S61 (e): the entry `main(int argc, char **argv)` (record 0075 item 17), hand-emitted."""
import os
import sys
from lib import *
import gen_a
from gen_a import H

OUT = gen_a.OUT
PF = "ptr_schar"   # the pointer-to-plain-char cell field: v_ptr_schar / d_ptr_schar
AC, AV = "p_argc__0", "p_argv__1"
SH = "write / 2"


def wf_val(x):
    return (f"({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x}))))")


def argv_cnt():
    return f"({AC} + 1)"


def qv(body, cnt=None, p=AV):
    return qr(p, cnt or argv_cnt(), body)


def entry_rows(p=AV, ac=AC, sh=SH, nonnull=True):
    """the rows program_start ensures about argc and argv (item 17), and which main holds"""
    cnt = f"({ac} + 1)"
    c = cell(p)
    rows = [
        f"((-2147483648) <= {ac}) && ({ac} <= 2147483647)",
        f"0 <= {ac}",
        f"{p} != null",
        wfn(p),
        f"(offset_of({p}) + {cnt}) <= len(block_of({p}))",
        qr(p, cnt, f"acc({c}.v_{PF}, {sh})"),
        qr(p, cnt, f"acc({c}.d_{PF}, {sh})"),
        qr(p, cnt, f"{c}.d_{PF}"),
        qr(p, cnt, f"({wf_val(c + '.v_' + PF)})"),
        f"acc(lvloc(block_of({p})).lv, {sh})",
        f"{cell(p, f'offset_of({p}) + {ac}')}.v_{PF} == null",
    ]
    if nonnull:
        rows.append(qr(p, ac, f"{c}.v_{PF} != null"))
    if LIVEFRAC:
        rows.append(qr(p, ac, f"ARGV_LIVE(block_of({c}.v_{PF}))"))
    return rows


LIVEFRAC = False


def program_start(mut=None):
    rows = entry_rows(nonnull=(mut != "nonnull_missing"))
    out = ["// cerastes:trusted-contract program start: the entry's arguments (decision 0041 item 4; record 0075 item 17): 0 <= argc, a read share of argv[0 .. argc] with its flags and liveness, argv[argc] == NULL, every argv[i] below argc non-null; nothing about what argv[i] points to",
           f"method program_start({AC}: Int, {AV}: Ref)"]
    out += [f"  ensures {r}" for r in rows]
    out.append("  decreases _")
    return out


def ptr_frame_inv(kl):
    c = cell(AV)
    cnt = argv_cnt()
    return [
        f"invariant ({AV} != null) ==> acc(lvloc(block_of({AV})).lv, {kl})",
        "invariant " + qr(AV, cnt, f"acc({c}.v_{PF}, {SH})"),
        "invariant " + qr(AV, cnt, f"acc({c}.d_{PF}, {SH})"),
        f"invariant forall k: Int :: {{ loc(block_of({AV}), k) }} (((offset_of({AV}) <= k) && (k < (offset_of({AV}) + {cnt}))) && old[lh_0]({c}.d_{PF})) ==> {c}.d_{PF}",
        f"invariant forall k: Int :: {{ loc(block_of({AV}), k) }} (((offset_of({AV}) <= k) && (k < (offset_of({AV}) + {cnt}))) && {c}.d_{PF}) ==> ({wf_val(c + '.v_' + PF)})",
        "invariant " + qr(AV, cnt, f"({c}.v_{PF} == old[lh_0]({c}.v_{PF}))"),
    ]


def mk_main(mut=None):
    """int main(int argc, char **argv) { int count = 0; int i = 0; while (i < argc) { if (argv[i] != NULL) ++count; ++i; } CERASTES_CHECK(count == argc); [argv[i][0]] return 0; }"""
    cnt = argv_cnt()
    c = cell(AV)
    kl = "kl_p_argv__1__0"
    body = ["var v_argc__0: Int", "var v_argv__1: Ref", "var v_count__2: Int", "var v_i__3: Int", f"var {kl}: Perm",
            "var t__0: Ref", "var t__1: Int",
            f"v_argc__0 := {AC}", f"v_argv__1 := {AV}",
            f"program_start({AC}, {AV})",
            "v_count__2 := 0", "v_i__3 := 0",
            f"{kl} := perm(lvloc(block_of({AV})).lv)",
            "assert " + qr(AV, cnt, f"acc({c}.v_{PF}, {SH})"),
            "assert " + qr(AV, cnt, f"acc({c}.d_{PF}, {SH})"),
            "label lh_0", "while (((v_i__3 < v_argc__0) ? 1 : 0) != 0)"]
    inv = ["invariant ((-2147483648) <= v_i__3) && (v_i__3 <= 2147483647)", "invariant ((-2147483648) <= v_count__2) && (v_count__2 <= 2147483647)"]
    inv += ptr_frame_inv(kl)
    if LIVEFRAC:
        inv.append("invariant " + qr(AV, AC, f"ARGV_LIVE(block_of({cell(AV)}.v_{PF}))"))
    inv += ["invariant ((((0 <= v_i__3) && (v_i__3 <= v_argc__0)) && (v_count__2 == v_i__3)) ? 1 : 0) != 0",
            "invariant (((((0 <= v_i__3) && (v_i__3 <= v_argc__0)) && (v_count__2 == v_i__3)) ? 1 : 0) != 0) ==> (!(((v_argc__0 - v_i__3) < (-2147483648)) || (2147483647 < (v_argc__0 - v_i__3))))",
            "decreases v_argc__0 - v_i__3"]
    body += indent(inv, 2)
    body.append("{")
    lb = ["assert v_argv__1 != null", "assert (v_argv__1 != null) ==> (perm(lvloc(block_of(v_argv__1)).lv) > none)",
          "assert !(((offset_of(v_argv__1) + v_i__3) < 0) || (len(block_of(v_argv__1)) <= (offset_of(v_argv__1) + v_i__3)))",
          f"assert perm(loc(block_of(v_argv__1), offset_of(v_argv__1) + v_i__3).v_{PF}) > none",
          f"assert loc(block_of(v_argv__1), offset_of(v_argv__1) + v_i__3).d_{PF}",
          f"t__0 := loc(block_of(v_argv__1), offset_of(v_argv__1) + v_i__3).v_{PF}"]
    if mut != "nolive_row" and not LIVEFRAC:
        lb.append("assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)")
    if LIVEFRAC:
        lb.append("assert (t__0 != null) ==> ((perm(lvloc(block_of(t__0)).lv) > none) || ARGV_LIVE(block_of(t__0)))")
    lb += ["if (((t__0 != null) ? 1 : 0) != 0) {",
           "  assert !(((v_count__2 + 1) < (-2147483648)) || (2147483647 < (v_count__2 + 1)))",
           "  v_count__2 := v_count__2 + 1", "}",
           "assert !(((v_i__3 + 1) < (-2147483648)) || (2147483647 < (v_i__3 + 1)))", "v_i__3 := v_i__3 + 1",
           f"assert ({AV} != null) ==> (!(perm(lvloc(block_of({AV})).lv) < {kl}))",
           "assert " + qr(AV, cnt, f"acc({c}.v_{PF}, {SH})"),
           "assert " + qr(AV, cnt, f"acc({c}.d_{PF}, {SH})")]
    body += indent(lb, 2)
    body.append("}")
    body.append("assert ((v_count__2 == v_argc__0) ? 1 : 0) != 0")
    if mut == "read":
        # argv[0][0]: load argv[0] then read its first character: the characters are not modelled
        body += ["if (((v_argc__0 > 0) ? 1 : 0) != 0) {"]
        body += indent(["assert v_argv__1 != null",
                 "assert (v_argv__1 != null) ==> (perm(lvloc(block_of(v_argv__1)).lv) > none)",
                 "assert !(((offset_of(v_argv__1) + 0) < 0) || (len(block_of(v_argv__1)) <= (offset_of(v_argv__1) + 0)))",
                 f"assert perm(loc(block_of(v_argv__1), offset_of(v_argv__1) + 0).v_{PF}) > none",
                 f"assert loc(block_of(v_argv__1), offset_of(v_argv__1) + 0).d_{PF}",
                 f"t__0 := loc(block_of(v_argv__1), offset_of(v_argv__1) + 0).v_{PF}",
                 "assert t__0 != null",
                 "assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)",
                 "assert !(((offset_of(t__0) + 0) < 0) || (len(block_of(t__0)) <= (offset_of(t__0) + 0)))",
                 "assert perm(loc(block_of(t__0), offset_of(t__0) + 0).v_schar) > none",
                 "assert loc(block_of(t__0), offset_of(t__0) + 0).d_schar",
                 "t__1 := loc(block_of(t__0), offset_of(t__0) + 0).v_schar"], 2)
        body.append("}")
    body.append("res := 0")
    if mut == "vacuity":
        body.append("assert false")
    body += ["goto l_end", "assert false", "label l_end"]
    sig = f"method f_main__0({AC}: Int, {AV}: Ref) returns (res: Int)"
    return ["// C/C++ function `main` (item 17: the entry with its arguments; a loop over argv[i] counting non-null entries)"] + fn_lines(sig, [], ["((-2147483648) <= res) && (res <= 2147483647)"], "decreases", body)


def prog(name, head, methods, expect="verified", mut=None):
    lines = [f"// expect: {expect}"] + head + ["", "// cerastes: Viper emitted from VIR (internal/encoding.md); do not edit", ""]
    lines += ["// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell",
              "field v_schar: Int", "field d_schar: Bool", f"field v_{PF}: Ref", f"field d_{PF}: Bool", "field lv: Bool", ""]
    lines += block_dom(["function ARGV_LIVE(b: Block): Bool"] if LIVEFRAC else []) + [""]
    lines += program_start(mut) + [""]
    for m in methods:
        lines += m + [""]
    open(os.path.join(OUT, name + ".vpr"), "w").write("\n".join(lines).rstrip("\n") + "\n")


if __name__ == "__main__":
    prog("s61_e_main_loadrow_fail", H(["S61 (e) record 0075 item 17 with today's load rule: `int main(int argc, char **argv)`; program_start(argc, argv) ensures 0 <= argc, a read share (`write / 2`) of argv[0 .. argc] with its flags and liveness, `argv[argc] == NULL`, and every argv[i] below argc non-null; main loops over argv[i] counting non-null entries. FAILS at the load row `(argv[i] != null) ==> perm(lvloc(block_of(argv[i])).lv) > none` (nothing holds the liveness of the block argv[i] points to): the loop of item 17 does not verify as item 17 is written. See s61_e_main_argvlive.vpr for the variant that does."]), [mk_main()])
    LIVEFRAC = True
    prog("s61_e_main_argvlive", H(["S61 (e) variant of s61_e_main.vpr (the one that verifies with item 17's loop): a pure domain function `ARGV_LIVE(b: Block): Bool` (no axiom, no body) and one more ensures row of program_start, `forall k in [0, argc): ARGV_LIVE(block_of(argv[k]))`; the load row of a pointer read from memory becomes `(t != null) ==> (perm(lv) > none || ARGV_LIVE(block_of(t)))`, as the rows of a global's block have `|| lvloc(block_of(t)) == lvloc(GB_g())`. The characters stay unreadable: no cell permission is held. Verifies."]), [mk_main()])
    prog("s61_e_main_argvlive_read_fail", H(["S61 (e) argv[0][0] with the ARGV_LIVE row: the load of argv[0] passes, the read of its first character fails (no permission to the cell: category permission)."]), [mk_main("read")])
    prog("s61_e_main_argvlive_vacuity_fail", H(["S61 (e) vacuity twin of s61_e_main_argvlive.vpr."]), [mk_main("vacuity")])
    prog("s61_e_main_argvlive_nonnull_fail", H(["S61 (e) twin of s61_e_main_argvlive.vpr: program_start without the non-null row of every argv[i] below argc: the check `count == argc` fails."]), [mk_main()], mut="nonnull_missing")
    print("ok")
