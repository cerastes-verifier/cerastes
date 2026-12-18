#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Writes the hand-written base programs of the lint's literal-block rules (record 0075 items 8 to 10 and 18; M4.6 Part C1): `lit_base.vpr` (three literal blocks, no globals) and `lit_globals.vpr` (the same with a
global `int`), each with a generated position map.  The rows are written with the spacing and parenthesization of `build/m4.6/s5/part-c-vir.md` sections 2.2 to 2.9 (independent of the lint's own text builders), the
strlen method and its call block are the emitter's own text of `scripts/testdata/part_s/str_array.vpr` (Part B).  These are not the encoder's output, but they carry what frozen/c1b's lowering prints (checked against its regeneration, M4.6 session 5): the lent amount capped at the group share
(`((perm(lvloc(block_of(P)).lv) < (write / D)) ? perm(lvloc(block_of(P)).lv) : (write / D)) / 2`) and a holder's return rows (the group's two permission rows and the liveness row of each held literal, in id order, before
the `goto` of the return).  `scripts/test_lint_viper.py` `LiteralBlockTests` edits them.

    python3 scripts/testdata/part_c1/make_literal_fixtures.py     (rewrites the .vpr and .map files next to it)
"""

import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
PART_S = HERE.parent / "part_s"

# the literals of the base program: "abc", "bc" and "Hi\xff" (a byte >= 128 is the byte minus 256), cells with the terminator
LITERALS = [[97, 98, 99, 0], [98, 99, 0], [72, 105, -1, 0]]


def cell(c):
    return f"({c})" if c < 0 else str(c)


def facts(k, n):
    return (f"((LIT_{k}() == loc(block_of(LIT_{k}()), offset_of(LIT_{k}()))) && (0 <= offset_of(LIT_{k}()))) && (((offset_of(LIT_{k}()) + {n}) <= len(block_of(LIT_{k}()))) "
            f"&& (lvloc(block_of(LIT_{k}())) == loc(block_of(LIT_{k}()), (-2))))")


def group(k, cells, d):
    n = len(cells)
    q = f"forall k: Int :: {{ loc(block_of(LIT_{k}()), k) }} ((offset_of(LIT_{k}()) <= k) && (k < (offset_of(LIT_{k}()) + {n}))) ==> "
    rows = [q + f"acc(loc(block_of(LIT_{k}()), k).v_schar, write / {d})", q + f"acc(loc(block_of(LIT_{k}()), k).d_schar, write / {d})", q + f"loc(block_of(LIT_{k}()), k).d_schar"]
    rows += [f"loc(block_of(LIT_{k}()), offset_of(LIT_{k}()) + {j}).v_schar == {cell(c)}" for j, c in enumerate(cells)]
    rows.append(f"acc(lvloc(block_of(LIT_{k}())).lv, write / {d})")
    return rows


def ret_rows(k, d, indent="  "):
    """The rows a holder asserts at its return for the literal `k` (il-analyst-c3 report 1 item 6): the group's value and flag permission rows as `assert`, then the liveness row."""
    g = group(k, LITERALS[k - 1], d)
    return [f"{indent}assert {g[0]}", f"{indent}assert {g[1]}", f"{indent}assert perm(lvloc(block_of(LIT_{k}())).lv) >= (write / {d})"]


def capped(p, d):
    """The amount of a string call whose pointer is a literal's, as `literal_lend_cap` prints it."""
    lv = f"perm(lvloc(block_of({p})).lv)"
    return f"(({lv} < (write / {d})) ? {lv} : (write / {d})) / 2"


def gb_facts():
    return "((len(GB_g__1()) == 1) && (lvloc(GB_g__1()) == loc(GB_g__1(), (-2))))"


def gb_row():
    c = "loc(GB_g__1(), 0)"
    return f"(((acc({c}.v_int) && acc({c}.d_int)) && {c}.d_int) && ({c}.v_int == 3)) && acc(lvloc(GB_g__1()).lv)"


def src_lines():
    return (PART_S / "str_array.vpr").read_text(encoding="utf-8").split("\n")


def method_text(lines, name):
    first = next(i for i, l in enumerate(lines) if l.startswith(f"method {name}("))
    last = next(i for i in range(first, len(lines)) if lines[i] == "}")
    return lines[first:last + 1]


def call_block(lines, base):
    """The emitter's own rows of a string call over a buffer (str_array.vpr, `from_array`: from the first one-past row to the call), as a list with the placeholders P (pointer), G (ghost), C (count), M (amount), R (result)."""
    first = next(i for i, l in enumerate(lines) if l.startswith("method f_from_array__1("))
    a = next(i for i in range(first, len(lines)) if "len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)" in lines[i])
    b = next(i for i in range(a, len(lines)) if "f_my_strlen__0(t__5, t__4, t__7)" in lines[i])
    out = []
    for l in lines[a:b + 1]:
        out.append(l.replace("t__5", "@P").replace("t__4", "@G").replace("t__6", "@C").replace("t__7", "@M").replace("t__8", "@R"))
    return out


def build(with_global):
    lines = src_lines()
    L = len(LITERALS)
    D = L + 1
    lv = next(i for i, l in enumerate(lines) if l.strip() == "function lvloc(b: Block): Ref") + 1  # the domain functions end with `lvloc`
    close = next(i for i in range(lv, len(lines)) if lines[i] == "}") + 1  # the line after the domain's closing brace
    out = lines[:lv]
    if with_global:
        out = lines[:3] + ["field v_int: Int", "field d_int: Bool"] + lines[3:lv]
        out.append("  unique function GB_g__1(): Block")
    out += [f"  function LIT_{k}(): Ref" for k in range(1, L + 1)]
    out += lines[lv:close]  # the axioms and the closing brace
    # the prelude blocks up to the first method
    j = next(i2 for i2, l in enumerate(lines) if l.startswith("// C/C++ function `my_strlen`"))
    out += lines[close:j]
    out.append("// cerastes:trusted-contract program start: every global, `static` local and literal block holds its initial value, each literal block at `write / (L + 1)` of its cells and liveness (decision 0041 item 4; record 0075 items 8 and 11)")
    out.append("method program_start()")
    if with_global:
        out.append("  ensures " + gb_facts())
    for k, c in enumerate(LITERALS, start=1):
        out.append("  ensures " + facts(k, len(c)))
    if with_global:
        out.append("  ensures " + gb_row())
    for k, c in enumerate(LITERALS, start=1):
        out += ["  ensures " + r for r in group(k, c, D)]
    out.append("  decreases _")
    out.append("")
    gf = [gb_facts()] if with_global else []

    def head(held):
        return [f"  requires {x}" for x in gf] + [f"  requires {facts(k, len(LITERALS[k - 1]))}" for k in held]

    def groups(held, kw, indent="  "):
        return [f"{indent}{kw} {r}" for k in held for r in group(k, LITERALS[k - 1], D)]

    # strlen: the emitter's text, with the global facts first when there are globals
    sl = method_text(lines, "f_my_strlen__0")
    sl_head = sl[0]
    body = sl[1:]
    out.append("// C/C++ function `my_strlen`")
    out.append(sl_head)
    out += [f"  requires {x}" for x in gf]
    out += body
    out.append("")
    cb = call_block(lines, "v_buf__0")
    # g: holder of LIT_3, names it through a local, reads a cell
    out += ["// C/C++ function `g`", "method f_g__1() returns (res: Int)"]
    out += head([3]) + groups([3], "requires")
    out += ["  ensures (0 <= res) && (res <= 18446744073709551615)"] + groups([3], "ensures")
    out += ["  decreases", "{", "  var v_p__0: Ref", "  v_p__0 := LIT_3()", "  assert v_p__0 != null", "  assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
            "  assert !(((offset_of(v_p__0) + 1) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + 1)))", "  assert perm(loc(block_of(v_p__0), offset_of(v_p__0) + 1).v_schar) > none",
            "  assert loc(block_of(v_p__0), offset_of(v_p__0) + 1).d_schar", "  res := 0"]
    out += ret_rows(3, D) + ["  goto l_end", "  assert false", "  label l_end", "}", ""]
    # f: holder of 1, 2 and 3: a LiteralConst call (strlen("abc" + 1)), a LiteralBlock call (a local tied to "bc"), a loop over the local, a call of g
    out += ["// C/C++ function `f`", "method f_f__2() returns (res: Int)"]
    out += head([1, 2, 3]) + groups([1, 2, 3], "requires")
    out += ["  ensures (0 <= res) && (res <= 18446744073709551615)"] + groups([1, 2, 3], "ensures")
    out += ["  decreases", "{", "  var v_q__0: Ref", "  var v_j__1: Int", "  var v_n__2: Int", "  var v_m__3: Int", "  var t__0: Ref", "  var t__1: Int", "  var t__2: Int", "  var t__3: Perm", "  var t__4: Int",
            "  var t__5: Ref", "  var t__6: Int", "  var t__7: Int", "  var t__8: Perm", "  var t__9: Int", "  var t__10: Int", "  v_q__0 := LIT_2()", "  v_j__1 := 0", "  while (true)",
            "    invariant ((-2147483648) <= v_j__1) && (v_j__1 <= 2147483647)"]
    out += groups([1, 2, 3], "invariant", "    ")
    out += ["    invariant ((v_j__1 <= 2) ? 1 : 0) != 0", "    decreases 2 - v_j__1", "  {",
            "    assert v_q__0 != null", "    assert (v_q__0 != null) ==> (perm(lvloc(block_of(v_q__0)).lv) > none)",
            "    assert !(((offset_of(v_q__0) + v_j__1) < 0) || (len(block_of(v_q__0)) <= (offset_of(v_q__0) + v_j__1)))", "    assert perm(loc(block_of(v_q__0), offset_of(v_q__0) + v_j__1).v_schar) > none",
            "    assert loc(block_of(v_q__0), offset_of(v_q__0) + v_j__1).d_schar",
            "    if (!(((loc(block_of(v_q__0), offset_of(v_q__0) + v_j__1).v_schar != 0) ? 1 : 0) != 0)) {", "      goto l_brk__0", "    }",
            "    assert !(((v_j__1 + 1) < (-2147483648)) || (2147483647 < (v_j__1 + 1)))", "    v_j__1 := v_j__1 + 1", "  }", "  label l_brk__0"]
    # LiteralConst: strlen("abc" + 1): the pointer temporary t__0 bound to the literal's address, the ghost length the constant 2
    cc = [l for l in cb if not ("wildcard" in l)]
    block = []
    for l in cc:
        if "str_fz_schar" in l:
            block.append("  @G := 2")
        elif l.strip().startswith("@P := loc(block_of(v_buf__0)"):
            block.append("  @P := loc(block_of(LIT_1()), offset_of(LIT_1()) + 1)")
        elif "len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)" in l:
            block.append("  assert !(((offset_of(LIT_1()) + 1) < 0) || (len(block_of(LIT_1())) < (offset_of(LIT_1()) + 1)))")
        else:
            block.append(l)
    rep = {"@P": "t__0", "@G": "t__1", "@C": "t__2", "@M": "t__3", "@R": "t__4"}
    for l in block:
        if l.strip().startswith("@M :="):
            l = f"  t__3 := {capped('t__0', D)}"
        for a, b in rep.items():
            l = l.replace(a, b)
        out.append(l)
    out += ["  v_n__2 := t__4"]
    # LiteralBlock: a local tied to "bc", passed as a string (the search over the literal's cells up to its end)
    cb2 = []
    for l in cb:
        if "len(block_of(v_buf__0)) < (offset_of(v_buf__0) + 0)" in l:
            continue
        if l.strip().startswith("@P := loc(block_of(v_buf__0)"):
            cb2.append("  @P := v_q__0")
        else:
            cb2.append(l.replace("(offset_of(v_buf__0) + 4)", "(offset_of(LIT_2()) + 3)").replace("offset_of(v_buf__0) + 4", "offset_of(LIT_2()) + 3"))
    rep2 = {"@P": "t__5", "@G": "t__6", "@C": "t__7", "@M": "t__8", "@R": "t__9"}
    for l in cb2:
        if l.strip().startswith("@M :="):
            l = f"  t__8 := {capped('t__5', D)}"
        for a, b in rep2.items():
            l = l.replace(a, b)
        out.append(l)
    out += ["  v_m__3 := t__9", "  t__10 := f_g__1()", "  res := v_j__1"]
    out += [r for k in (1, 2, 3) for r in ret_rows(k, D)] + ["  goto l_end", "  assert false", "  label l_end", "}", ""]
    # h: a holder only by calling g
    out += ["// C/C++ function `h`", "method f_h__3() returns (res: Int)"]
    out += head([3]) + groups([3], "requires")
    out += ["  ensures (0 <= res) && (res <= 18446744073709551615)"] + groups([3], "ensures")
    out += ["  decreases", "{", "  var t__0: Int", "  t__0 := f_g__1()", "  res := t__0"]
    out += ret_rows(3, D) + ["  goto l_end", "  assert false", "  label l_end", "}", ""]
    # main: the entry holds everything from program_start, no literal row in its contract; a loop of its own carries every group
    out += ["// C/C++ function `main`", "method f_main__4() returns (res: Int)", "  ensures ((-2147483648) <= res) && (res <= 2147483647)", "  decreases", "{",
            "  var v_p__0: Ref", "  var v_i__1: Int", "  var t__0: Int", "  var t__1: Int", "  program_start()", "  v_p__0 := LIT_1()", "  v_i__1 := 0", "  while (true)",
            "    invariant ((-2147483648) <= v_i__1) && (v_i__1 <= 2147483647)"]
    out += groups([1, 2, 3], "invariant", "    ")
    out += ["    invariant ((v_i__1 <= 3) ? 1 : 0) != 0", "    decreases 3 - v_i__1", "  {",
            "    assert v_p__0 != null", "    assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)",
            "    assert !(((offset_of(v_p__0) + v_i__1) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + v_i__1)))", "    assert perm(loc(block_of(v_p__0), offset_of(v_p__0) + v_i__1).v_schar) > none",
            "    assert loc(block_of(v_p__0), offset_of(v_p__0) + v_i__1).d_schar",
            "    if (!(((loc(block_of(v_p__0), offset_of(v_p__0) + v_i__1).v_schar != 0) ? 1 : 0) != 0)) {", "      goto l_brk__0", "    }",
            "    assert !(((v_i__1 + 1) < (-2147483648)) || (2147483647 < (v_i__1 + 1)))", "    v_i__1 := v_i__1 + 1", "  }", "  label l_brk__0",
            "  t__0 := f_f__2()", "  t__1 := f_h__3()", "  res := 0", "  goto l_end", "  assert false", "  label l_end", "}", ""]
    # the definition checks
    wf = [("f_my_strlen__0__wf", method_text(lines, "f_my_strlen__0__wf")), ("f_from_array__1__wf", None)]
    for name, text in wf[:1]:
        out.append("// well-formedness of the contract of C/C++ function `my_strlen`")
        out.append(text[0])
        out += [f"  requires {x}" for x in gf]
        out += text[1:]
        out.append("")
    for k, name in ((1, "g"), (2, "f"), (3, "h")):
        out += [f"// well-formedness of the contract of C/C++ function `{name}`", f"method f_{name}__{k}__wf(res: Int)"]
        out += [f"  requires {x}" for x in gf]
        out += ["  requires (0 <= res) && (res <= 18446744073709551615)", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    return "\n".join(out).rstrip("\n") + "\n"


def make_map(text):
    """The position map of the check lines: every requires/ensures/invariant/assert/call gets the entry of its kind, as the lint's own readers want them (a marked wildcard row, the application line, a call)."""
    sys.path.insert(0, str(HERE.parent.parent))
    import lint_viper as lv  # noqa: E402
    src, decls, _p, _b = lv.masked_source(text)
    methods = {d.name for d in decls if d.kind == "method"}
    kinds = {"assert": ("assert.failed", "check"), "requires": ("not.wellformed", "internal"), "ensures": ("not.wellformed", "internal"), "invariant": ("invariant.not.preserved", "invariant-preserved")}
    rows = []
    for i, code in enumerate(src.code, start=1):
        m = lv.CHECK_LINE_RE.match(code)
        if m:
            k = m.group(1)
            if k == "decreases":
                if lv.DECREASES_LINE_RE.match(code).group("measure").strip() not in ("", "_"):
                    rows.append((i, "termination.failed", "termination"))
                continue
            ident, cat = kinds[k]
            if k == "assert" and "forall" in code and "acc(" in code:
                ident, cat = "assert.failed[insufficient.permission]", "permission"
            elif k == "assert" and re.match(r"^\s*assert perm\(lvloc\(block_of\(LIT_[0-9]+\(\)\)\)\.lv\) >= ", code):
                cat = "permission"  # a holder's return row: the liveness of a literal's group (a plain `assert.failed`)
            rows.append((i, ident, cat))
            if k == "ensures":
                rows.append((i, "postcondition.violated", "postcondition"))
            if k == "invariant":
                rows.append((i, "invariant.not.established", "invariant-preserved"))
        elif lv.STR_FZ_BIND_RE.match(code):
            rows.append((i, lv.APPLICATION_ID, lv.APPLICATION_CATEGORY))
        elif (c := lv.CallStatement().match(code)) and c.group("name") in methods:
            rows.append((i, "call.precondition", "precondition"))
    return "\n".join("\t".join([str(i), ident, cat, "lit.c", str(i), "1", lv.APPLICATION_MESSAGE if ident == lv.APPLICATION_ID else f"m{i}"]) for i, ident, cat in rows) + "\n"


def main():
    for name, g in (("lit_base", False), ("lit_globals", True)):
        text = build(g)
        (HERE / f"{name}.vpr").write_text(text, encoding="utf-8")
        (HERE / f"{name}.vpr.map").write_text(make_map(text), encoding="utf-8")
        print("wrote", name)


if __name__ == "__main__":
    main()
