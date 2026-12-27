#!/usr/bin/env python3
"""unfreeze_test.py [<base.vpr> <frozen.vpr>]: unfreeze.py over the planning's spike pair (cl.vpr, cl_frozen.vpr), which must be explained, and over altered copies, each of which must stay a difference.
Part 1: the spike as it is (`--no-rows`: it has no `internal` rows).  Part 2: the spike with the rows the lowering emits before a freeze and a position map (the default mode).
Part 3: a real regeneration pair (unfreeze-real/) with the structure, array and `switch` shapes, and altered copies of it.  A local's only edge freeze
dropped leaves no difference from the base text and is the lint's to see, not this tool's.  The array's freeze is the call of `fz_arr_T`: the spike's two
quantified `exhale`s are rewritten to it.  Part 4: two pairs with a loop's written `reads(*c)` beside a frozen cell (its amount capped at the const share; `wt` with the condition on the pointer's place), and altered copies.  Writes under build/s15/s1/edg-backend-e/unfreeze-test/."""
import importlib.util
import re
import sys
from pathlib import Path

S = Path(__file__).resolve().parents[1]
W = S.parents[2]
spec = importlib.util.spec_from_file_location("unfreeze", S / "tools/unfreeze.py")
U = importlib.util.module_from_spec(spec)
spec.loader.exec_module(U)
OUT = S / "edg-backend-e/unfreeze-test"
SRC = W / "internal/pending/s15/planning/spikes/cl.c"

K_EX = "  exhale acc(v_k__0.v_int, write / 2) && acc(v_k__0.d_int, write / 2)"
K_ROW = "  assert !((perm(v_k__0.v_int) != write) || (perm(v_k__0.d_int) != write))"
A_EX = ["  exhale forall k: Int :: { loc(block_of(v_a__2), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__2), k)." + f + ", write / 2)" for f in ("v_int", "d_int")]
A_CALL = "  fz_arr_int(v_a__2, 3)"
A_ROW = ["  assert forall k: Int :: { loc(block_of(v_a__2), k) } ((0 <= k) && (k < 3)) ==> acc(loc(block_of(v_a__2), k)." + f + ")" for f in ("v_int", "d_int")]
K_LINE, A_LINE = 19, 21


def write(name: str, lines: list[str], rows: dict[int, list[list[str]]] | None) -> Path:
    p = OUT / name
    p.write_text("\n".join(lines))
    m = Path(str(p) + ".map")
    if rows is None:
        m.unlink(missing_ok=True)
    else:
        m.write_text("".join("\t".join([str(k), *r]) + "\n" for k in sorted(rows) for r in rows[k]))
    return p


def explained(base: Path, new: Path, no_rows: bool) -> tuple[bool, list[str]]:
    problems = U.invert(base, new, no_rows)[1]
    return not problems, problems


def with_calls(frz: list[str]) -> list[str]:
    """The spike as the lowering writes it now: the array's two quantified `exhale`s are the call of `fz_arr_int`, and the file carries the method."""
    at = frz.index(A_EX[0])
    assert frz[at + 1] == A_EX[1]
    lines = frz[:at] + [A_CALL] + frz[at + 2:]
    end = lines.index("", next(i for i, l in enumerate(lines) if l.startswith("method alloc_int(")))
    return lines[:end + 1] + U.fz_method("int") + [""] + lines[end + 1:]


def replace(lines: list[str], old: str, new: list[str], nth: int = 0) -> list[str]:
    at = [i for i, l in enumerate(lines) if l == old][nth]
    return lines[:at] + new + lines[at + 1:]


def row(line: int, tag: str, message: str) -> list[str]:
    return ["assert.failed", tag, str(SRC), str(line), "5", message]


def main(argv: list[str]) -> int:
    pdir = W / "internal/pending/s15/planning/spikes/out"
    base_f, frozen_f = (Path(argv[1]), Path(argv[2])) if len(argv) == 3 else (pdir / "cl.vpr", pdir / "cl_frozen.vpr")
    OUT.mkdir(parents=True, exist_ok=True)
    old = base_f.read_text().split("\n")
    raw = frozen_f.read_text().split("\n")
    frz = with_calls(raw)
    failed = 0

    def expect(label: str, got: tuple[bool, list[str]], want: bool) -> None:
        nonlocal failed
        ok = got[0] == want
        failed += not ok
        print(f"{'ok  ' if ok else 'FAIL'} {label}: {'explained' if got[0] else 'reported: ' + got[1][0][:130]}")

    # part 1: the spike
    base = write("base1.vpr", old, None)
    expect("spike explained", explained(base, write("s.vpr", frz, None), True), True)
    expect("spike, default mode (no internal rows)", explained(base, write("s.vpr", frz, None), False), False)
    expect("the quantified `exhale` is no freeze", explained(base, write("s.vpr", raw, None), True), False)
    k2 = "  exhale acc(v_k__0.v_int, write / 3) && acc(v_k__0.d_int, write / 3)"
    expect("freeze of k at write / 3", explained(base, write("m.vpr", replace(frz, K_EX, [k2]), None), True), False)
    exit_k = next(l for l in frz if l.strip().startswith("exhale (acc(v_k__0"))
    expect("exit of k at write / 3", explained(base, write("m.vpr", replace(frz, exit_k, [exit_k.replace("write / 2", "write / 3")]), None), True), False)
    exit_a = next(l for l in frz if l.strip().startswith("assert forall") and "v_a__2" in l and "write / 2" in l)
    expect("a loop or exit row of the array at write / 3", explained(base, write("m.vpr", replace(frz, exit_a, [exit_a.replace("write / 2", "write / 3")]), None), True), False)
    expect("second freeze of k", explained(base, write("m.vpr", replace(frz, K_EX, [K_EX, K_EX]), None), True), False)
    expect("second freeze of the array", explained(base, write("m.vpr", replace(frz, A_CALL, [A_CALL, A_CALL]), None), True), False)
    other = "  exhale acc(v_x__9.v_int, write / 2) && acc(v_x__9.d_int, write / 2)"
    expect("freeze of another local in k's place", explained(base, write("m.vpr", replace(frz, K_EX, [other]), None), True), False)
    expect("an extra freeze of another local", explained(base, write("m.vpr", replace(frz, K_EX, [K_EX, other.replace("v_x__9", "v_q__1")]), None), True), True)
    print("     (an extra freeze of a local whose rows do not change is removed: only the source line or table T-L can tell it apart; part 2 checks the line)")
    expect("the array's freeze names another block", explained(base, write("m.vpr", replace(frz, A_CALL, [A_CALL.replace("v_a__2", "v_b__7")]), None), True), False)
    expect("a call with N - 1", explained(base, write("m.vpr", replace(frz, A_CALL, [A_CALL.replace("3)", "2)")]), None), True), False)
    expect("a call with N + 1", explained(base, write("m.vpr", replace(frz, A_CALL, [A_CALL.replace("3)", "4)")]), None), True), False)
    head = frz.index("method fz_arr_int(r: Ref, n: Int)")
    size = len(U.fz_method("int"))
    body = frz[:head + size - 1] + ["  inhale false // cerastes:inhale-ok x"] + frz[head + size - 1:]
    expect("the method with a statement in its body", explained(base, write("m.vpr", body, None), True), False)
    tag = frz[:head] + ["// cerastes:trusted-contract x"] + frz[head:]
    expect("the method under a trusted tag", explained(base, write("m.vpr", tag, None), True), False)
    nobody = frz[:head + size - 2] + frz[head + size:]
    expect("the method without a body", explained(base, write("m.vpr", nobody, None), True), False)
    half = U.fz_method("int")[3]
    expect("an `ensures` of the method at `write`", explained(base, write("m.vpr", replace(frz, half, [half.replace(", write / 2)", ")")]), None), True), False)
    expect("an `ensures` of the method dropped", explained(base, write("m.vpr", replace(frz, U.fz_method("int")[5], []), None), True), False)
    extra = replace(frz, "  label l_end", ["  fz_arr_int(v_q__1, 3)", "  label l_end"])
    expect("a call that is no freeze", explained(base, write("m.vpr", extra, None), True), False)
    lone = base.read_text().split("\n")
    end = lone.index("", next(i for i, l in enumerate(lone) if l.startswith("method alloc_int(")))
    expect("the method without any call", explained(base, write("m.vpr", lone[:end + 1] + U.fz_method("int") + [""] + lone[end + 1:], None), True), False)

    # part 2: the rows before a freeze, with a map
    new = replace(replace(frz, K_EX, [K_ROW, K_EX]), A_CALL, [*A_ROW, A_CALL])
    mapped = {i + 1 for i, l in enumerate(new) if l == K_ROW or l in A_ROW or l == A_CALL}
    store = next(i for i, l in enumerate(new) if l.strip() == "v_k__0.v_int := 7") - 1  # the store's row, which the base holds too
    rows = {}
    for i, l in enumerate(new):
        if i + 1 in mapped:
            rows[i + 1] = [row(K_LINE if "v_k__0" in l else A_LINE, "internal", "internal check: freeze")]
    mhead = new.index("method fz_arr_int(r: Ref, n: Int)")
    for k in range(1, 7):
        rows[mhead + k + 1] = [row(A_LINE, "internal", "internal check: method")]
    rows[store + 1] = [row(K_LINE, "internal", "store")]
    last = next(i for i, l in enumerate(new) if l.strip() == "assert false")
    rows[last + 1] = [row(30, "leak", "the end")]
    old_rows = {old.index(new[store]) + 1: rows[store + 1], next(i for i, l in enumerate(old) if l.strip() == "assert false") + 1: rows[last + 1]}
    base = write("base2.vpr", old, old_rows)
    expect("spike with its rows and map", explained(base, write("s.vpr", new, rows), False), True)

    def mutate(label: str, lines: list[str], mrows: dict, want: bool = False) -> None:
        expect(label, explained(base, write("m.vpr", lines, mrows), False), want)

    def shift(at: int, by: int) -> dict:
        return {(k + by if k > at else k): v for k, v in rows.items()}

    kr = new.index(K_EX) - 1  # the freeze's row (the store's row has the same text)
    assert new[kr] == K_ROW
    mutate("k's row not tagged internal", new, {**rows, kr + 1: [row(K_LINE, "permission", "internal check: freeze")]})
    mutate("k's freeze without its row", new[:kr] + new[kr + 1:], {(k - 1 if k > kr + 1 else k): v for k, v in rows.items() if k != kr + 1})
    mutate("k's row for the value only", replace(new, K_ROW, ["  assert !((perm(v_k__0.v_int) != write))"], 1), rows)
    mutate("k's row asks less than write", replace(new, K_ROW, [K_ROW.replace("!= write", "== none")], 1), rows)
    ar = new.index(A_ROW[1])
    mutate("the array's flag row dropped", new[:ar] + new[ar + 1:], {(k - 1 if k > ar + 1 else k): v for k, v in rows.items() if k != ar + 1})
    mutate("second freeze of k with its row", replace(new, K_EX, [K_EX, K_ROW, K_EX]), {**shift(new.index(K_EX) + 1, 2), new.index(K_EX) + 2: rows[kr + 1]})
    mutate("a map row moved", new, {**{k: v for k, v in rows.items() if k != last + 1}, last: rows[last + 1]})
    call = new.index(A_CALL)
    mutate("the call's row not tagged internal", new, {**rows, call + 1: [row(A_LINE, "permission", "internal check: freeze")]})
    mutate("a row of the method not tagged internal", new, {**rows, mhead + 4: [row(A_LINE, "permission", "internal check: method")]})
    short = [l.replace("(k < 3)", "(k < 2)") if i in (call - 2, call - 1) else l for i, l in enumerate(new)]
    mutate("N - 1 in the call and in its two rows", replace(short, A_CALL, [A_CALL.replace("3)", "2)")]), rows)
    mutate("N - 1 in the call alone, with its rows", replace(new, A_CALL, [A_CALL.replace("3)", "2)")]), rows)
    other_rows = {**rows, kr + 1: [row(17, "internal", "internal check: freeze")]}  # line 17 of cl.c: no const
    mutate("the frozen local's line has no const", new, other_rows)
    # part 3: a real pair (the program of unfreeze-real/sw2.c with `const` blanked, then as written; regenerated by the S15 build): a structure with an array
    # member (`fz__`), arrays with their exact rows, switch edges, a loop with a `return`
    rdir = S / "tools/unfreeze-real"
    rb = rdir / "base/sw2.c23.vpr"
    rn = rdir / "new/sw2.c23.vpr"
    # the maps name the source at the path the pair was made at: the declaration-line check reads it there
    new3 = rn.read_text().split("\n")
    mh, mr = U.read_map(Path(str(rn) + ".map"))
    bh, br = U.read_map(Path(str(rb) + ".map"))
    base3 = write("base3.vpr", rb.read_text().split("\n"), br)
    expect("real pair explained", explained(base3, write("s.vpr", new3, mr), False), True)

    def drop(lines: list[str], mrows: dict, at: list[int]) -> tuple[list[str], dict]:
        kept = [i for i in range(len(lines)) if i not in at]
        return [lines[i] for i in kept], {n + 1: mrows[i + 1] for n, i in enumerate(kept) if i + 1 in mrows}

    def real(label: str, lines: list[str], mrows: dict) -> None:
        expect(label, explained(base3, write("m.vpr", lines, mrows), False), False)

    tags = {k: [r[1] for r in v] for k, v in mr.items()}
    res = U.invert_lines(new3, tags, False)
    k3 = [f for f in res.freezes if f[0].startswith("f_sw") and f[1].startswith("v_k__")]
    a3 = [f for f in res.freezes if f[0].startswith("f_sw") and f[1].startswith("v_a__")]
    if len(k3) != 2 or len(a3) != 3:
        expect(f"the real pair's switch shapes: {len(k3)} freezes of k, {len(a3)} of a", (False, ["not 2 and 3: regenerate unfreeze-real/"]), True)
    else:
        edge = a3[0]
        real("one switch edge's freeze dropped", *drop(new3, mr, [edge[2] - 1, *[k - 1 for k in edge[3]]]))
        at = next(i for i, l in enumerate(new3) if l.strip().startswith("assert perm(loc(block_of(") and l.endswith("== (write / 2)"))
        real("an exact array row at write / 3", [l.replace("write / 2", "write / 3") if i == at else l for i, l in enumerate(new3)], mr)
        at = next(i for i, l in enumerate(new3) if l.strip().startswith("assert !((perm(loc(member(") and "(write / 2)" in l)
        real("a structure's leaf exit row at write / 3", [l.replace("write / 2", "write / 3") if i == at else l for i, l in enumerate(new3)], mr)
        at = next(i for i, l in enumerate(new3) if l.strip().startswith("fz__"))
        real("a `fz__` line reading another object", [re.sub(r"v_s__\d+", "v_q__9", l) if i == at else l for i, l in enumerate(new3)], mr)
        own = k3[1]
        block = [new3[k - 1] for k in own[3]] + [new3[own[2] - 1]]
        at = own[2]
        lines = new3[:at] + block + new3[at:]
        moved = {(k + len(block) if k > at else k): v for k, v in mr.items()}
        moved.update({at + n + 1: mr[k] for n, k in enumerate(own[3])})
        real("a second freeze that stands before no edge", lines, moved)

    # the calls of the freeze in the real pair: the count, the array
    calls = [i for i, l in enumerate(new3) if l.strip().startswith("fz_arr_int(v_a__")]
    member = [i for i, l in enumerate(new3) if l.strip().startswith("fz_arr_schar(fz__")]
    other = [i for i, l in enumerate(new3) if l.strip().startswith("fz_arr_int(fz__")]
    assert calls and member and other, (calls, member, other)

    def swap(label: str, i: int, text: str) -> None:
        real(label, new3[:i] + [text] + new3[i + 1:], mr)

    for i, what in ((calls[0], "a local array"), (member[0], "a structure's array member")):
        n = int(re.search(r", (\d+)\)", new3[i]).group(1))
        swap(f"a call with N - 1, {what}", i, new3[i].replace(f", {n})", f", {n - 1})"))
        swap(f"a call with N + 1, {what}", i, new3[i].replace(f", {n})", f", {n + 1})"))
    near = next(i for i in other if i > calls[0])  # the next member array of `int[2]`, in the same method
    assert not any(new3[k].startswith("method ") for k in range(calls[0], near)) and ", 2)" in new3[calls[0]] and ", 2)" in new3[near], new3[near]
    swap("a call on another array of the same method and count", calls[0], re.sub(r"\(\w+,", "(" + re.search(r"\((\w+),", new3[near]).group(1) + ",", new3[calls[0]]))
    swap("a call on an array that the program does not have", calls[0], re.sub(r"\(\w+,", "(v_q__9,", new3[calls[0]]))
    swap("a call of the other element type's method", calls[0], new3[calls[0]].replace("fz_arr_int(", "fz_arr_schar("))
    real("a call dropped", *drop(new3, mr, [calls[-1]]))

    # part 4: a loop's written `reads(*c)` beside a frozen cell, its amount capped at the const share: audit-l/p/alias6.c and il-analyst-d/aud/wt.c (there with the condition that the pointer is on no
    # automatic place), `const` blanked, then as written
    for name in ("alias6", "wt"):
        gb, gn = rdir / f"base/{name}.c23.vpr", rdir / f"new/{name}.c23.vpr"
        gmr = U.read_map(Path(str(gn) + ".map"))[1]
        gbr = U.read_map(Path(str(gb) + ".map"))[1]
        old4 = gb.read_text().split("\n")
        new4 = gn.read_text().split("\n")
        base4 = write(f"base4-{name}.vpr", old4, gbr)
        expect(f"{name}: capped pair explained", explained(base4, write("s.vpr", new4, gmr), False), True)
        av = next(i for i, l in enumerate(new4) if l.strip().startswith("aw_v0__0 := (("))
        ad = next(i for i, l in enumerate(new4) if l.strip().startswith("aw_d0__0 := (("))
        line = new4[av]
        c = re.search(r"\? \(write / 2\) : perm\((v_c__\d+)\.v_int\)$", line).group(1)

        def cap(label: str, text: str, at: int = av, name: str = name) -> None:
            assert text != new4[at], label
            expect(f"{name}: {label}", explained(base4, write("m.vpr", new4[:at] + [text] + new4[at + 1:], gmr), False), False)

        cap("a cap at write / 3", line.replace("write / 2", "write / 3"))
        cap("a cap taking the whole amount where it is more", line.replace("? (write / 2) :", "? write :"))
        cap("a cap with `<=`", line.replace("(write / 2) < perm", "(write / 2) <= perm"))
        cap("a cap with its branches swapped", line.replace(f"? (write / 2) : perm({c}.v_int)", f"? perm({c}.v_int) : (write / 2)"))
        cap("a comparison over another pointer", line.replace(f"< perm({c}.v_int)", "< perm(v_q__9.v_int)"))
        cap("a comparison over the flag", line.replace(f"< perm({c}.v_int)", f"< perm({c}.d_int)"))
        cap("a value amount over the flag", line.replace(f"perm({c}.v_int)", f"perm({c}.d_int)"))
        cap("a flag amount over the value", new4[ad].replace(f"perm({c}.d_int)", f"perm({c}.v_int)"), ad)
        cap("another amount's line", line.replace("aw_v0__0 :=", "aw_l0__0 :=", 1))
        cap("a cap of a local that is no amount", line.replace("aw_v0__0 :=", "t__1 :=", 1))
        # both sides over a cell of another type: only the rule that a frozen cell of the field exists is left to see it
        schar = lambda ls: [l.replace(f"perm({c}.v_int)", f"perm({c}.v_schar)").replace(f"perm({c}.d_int)", f"perm({c}.d_schar)") if re.match(r"\s*aw_[vd]0__0 := ", l) else l for l in ls]
        other_base = write("base4-s.vpr", schar(old4), gbr)
        expect(f"{name}: a cap on a field with no frozen cell", explained(other_base, write("m.vpr", schar(new4), gmr), False), False)
        early = next(i for i, l in enumerate(new4) if l.startswith("  exhale acc(v_k__"))
        at = early - 1  # before the freeze's row, so that the freeze is still recognized
        moved = new4[:at] + [line] + new4[at:av] + new4[av + 1:]
        shifted = {(x + 1 if at < x <= av else x): v for x, v in gmr.items()}
        got = explained(base4, write("m.vpr", moved, shifted), False)
        expect(f"{name}: a capped amount before the freeze", got, False)
        assert "new `aw_v0__0 :" in got[1][0], got
        if name != "wt":
            continue
        k = re.search(r"&& \(v_c__\d+ != (v_k__\d+)\)\)\) &&", line).group(1)
        cap("a condition without `!`", line.replace("((!(", "((((", 1).replace("))) && ((write", "))) && ((write", 1))
        cap("a condition about another pointer", line.replace(f"({c} != {k}))", f"(v_q__9 != {k}))"))
        cap("a condition with `==`", line.replace(f"({c} != {k}))", f"({c} == {k}))"))
        cap("a condition comparing no frozen local", line.replace(f"({c} != {k}))", f"({c} != v_x__9))"))
        cap("a condition that is no comparison", line.replace(f"({c} != {k}))", "false)"))
        cap("a condition by `||`", line.replace("))) && ((write / 2) <", "))) || ((write / 2) <"))
        cap("a second condition", line.replace("))) && ((write / 2) <", "))) && (false && ((write / 2) <").replace(") ? (write / 2)", ")) ? (write / 2)"))
    print(f"{failed} failures")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
