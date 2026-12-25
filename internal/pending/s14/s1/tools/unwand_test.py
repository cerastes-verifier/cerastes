#!/usr/bin/env python3
"""unwand_test.py [--base <dir> --new <dir>]: unwand.py over the planning's K1 programs as the encoder writes them (every one must be explained), then over altered copies (every one must be reported):
each line that the inverse removes, dropped and altered in turn (the map renumbered with it), and the named mutants of the rule.  <dir>: the kept Viper of those programs without and with the walk
(edg-backend-c/spike-base and spike-new, from edg-backend-c/spike-vpr.sh).  Writes under build/s14/s1/edg-backend-c/unwand-test/."""
import importlib.util
import re
import sys
from pathlib import Path

S = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("unwand", S / "tools/unwand.py")
U = importlib.util.module_from_spec(spec)
spec.loader.exec_module(U)
OUT = S / "edg-backend-c/unwand-test"
NAMES = ["a1_last", "a2_holder", "a3_tree", "a4_break", "a5_return", "a6_append", "a7_write", "c2_headread", "c3_dispose_after", "c4_two_walks", "n1_rounds"]


def with_flag(src: Path, dst: Path) -> None:
    """A planning file of a build before question 1417, given its ghost `w_r` (a stand-in until the encoder's own files are read; a file that has `w_r` is copied)."""
    lines = src.read_text().split("\n")
    rows = U.read_map(Path(str(src) + ".map"))
    out: list[tuple[str, int | None]] = []
    have = any("w_r_" in l for l in lines)
    for i, l in enumerate(lines):
        g = re.fullmatch(r"(\s*)if \(perm\((acc\(PW_\w+\(w_c_(\d+)\).*)\) > none\) \{", l)
        if g and not have:
            out.append((f"{g.group(1)}if (w_r_{g.group(3)} && (perm({g.group(2)}) > none)) {{", i))
            continue
        out.append((l, i))
        for pattern, text in ((r"(\s*)var w_c_(\d+): Ref", "var w_r_{}: Bool"), (r"(\s*)w_c_(\d+) := null", "w_r_{} := false"), (r"(\s*)w_h_(\d+) := (?!null$)\w+", "w_r_{} := true")):
            m = re.fullmatch(pattern, l)
            if m and not have:
                out.append((m.group(1) + text.format(m.group(2)), None))
    dst.write_text("\n".join(t for t, _ in out))
    with open(str(dst) + ".map", "w") as f:
        for n, (_, i) in enumerate(out):
            for r in rows.get(i + 1, []) if i is not None else []:
                f.write("\t".join([str(n + 1), *r]) + "\n")


class Program:
    def __init__(self, base: Path, new: Path):
        self.base = base
        self.lines = new.read_text().split("\n")
        self.map = U.read_map(Path(str(new) + ".map"))

    def check(self, lines: list[str], rows: dict[int, list[list[str]]]) -> list[str]:
        """The problems of the altered file."""
        new = OUT / "mutant.vpr"
        new.write_text("\n".join(lines))
        with open(str(new) + ".map", "w") as f:
            for k in sorted(rows):
                for r in rows[k]:
                    f.write("\t".join([str(k), *r]) + "\n")
        return U.invert(self.base, new)[1]

    def without(self, idxs: set[int]) -> tuple[list[str], dict]:
        keep = [i for i in range(len(self.lines)) if i not in idxs]
        return [self.lines[i] for i in keep], {n + 1: self.map[i + 1] for n, i in enumerate(keep) if i + 1 in self.map}

    def moved(self, i: int, to: int) -> tuple[list[str], dict]:
        order = list(range(len(self.lines)))
        order.remove(i)
        order.insert(to, i)
        return [self.lines[j] for j in order], {n + 1: self.map[j + 1] for n, j in enumerate(order) if j + 1 in self.map}

    def with_line(self, i: int, text: str) -> tuple[list[str], dict]:
        ls = list(self.lines)
        ls[i] = text
        return ls, self.map

    def with_entry(self, i: int, column: int, value: str) -> tuple[list[str], dict]:
        rows = {k: [list(r) for r in v] for k, v in self.map.items()}
        rows[i + 1][0][column] = value
        return self.lines, rows

    def find(self, pattern: str, n: int = 0) -> int:
        return [i for i, l in enumerate(self.lines) if re.search(pattern, l)][n]

    def block(self, i: int) -> set[int]:
        depth = 0
        for j in range(i, len(self.lines)):
            depth += self.lines[j].count("{") - self.lines[j].count("}")
            if depth == 0:
                return set(range(i, j + 1))
        raise ValueError(i)


def altered(s: str) -> str:
    for old, new in (("w_c_", "w_p_"), ("w_p_", "w_c_"), (" == ", " != "), (" != ", " == "), ("write", "wildcard"), (" >= ", " > "), ("> none", "== write"), ("false", "true")):
        if old in s:
            return s.replace(old, new, 1)
    return s + " "


LINK = r"^\s*assert \(w_p_0 != null\) && \("
NAMED = [
    ("a1_last", "link row dropped", lambda p: p.without({p.find(LINK)}), "link row"),
    ("a3_tree", "link row loses a link", lambda p: p.with_line(p.find(LINK), re.sub(r" \|\| \(v_t__0 == loc\(member\(w_p_0, 1\), 0\)\.v_ptr_\w+\)", "", p.lines[p.find(LINK)])), "link(s)"),
    ("a3_tree", "link row over another pointer", lambda p: p.with_line(p.find(LINK), p.lines[p.find(LINK)].replace("member(w_p_0, 1)", "member(v_t__0, 1)")), "link row"),
    ("a1_last", "link row moved above the block rows", lambda p: p.moved(p.find(LINK), p.find(r"if \(v_n__0 != w_p_0\) \{") + 1), "link row"),
    ("a1_last", "link row doubled", lambda p: (p.lines[:p.find(LINK)] + [p.lines[p.find(LINK)]] + p.lines[p.find(LINK):], {k + (k > p.find(LINK)): v for k, v in p.map.items()}), "link row"),
    ("a1_last", "link row internal in the map", lambda p: p.with_entry(p.find(LINK), 1, "internal"), "link row"),
    ("a1_last", "link row with the step rows' text", lambda p: p.with_entry(p.find(LINK), 5, "the node this iteration passed cannot be closed"), "link row"),
    ("a1_last", "step row internal in the map", lambda p: p.with_entry(p.find(r"if \(v_n__0 != w_p_0\) \{") + 1, 1, "internal"), "step row"),
    ("a1_last", "step row at another position", lambda p: p.with_entry(p.find(r"if \(v_n__0 != w_p_0\) \{") + 1, 3, "999"), "positions"),
    ("a1_last", "give-back row internal in the map", lambda p: p.with_entry(p.find(r"^\s*assert perm\(PL_node__0\(w_c_0\)\) >= write"), 1, "internal"), "give-back"),
    ("a1_last", "give-back dropped", lambda p: p.without(set().union(*[p.block(i) for i, l in enumerate(p.lines) if re.match(r"^  if \(w_r_\d+ && ", l)])), "give-back"),
    ("a1_last", "reset dropped", lambda p: p.without({p.find(r"w_p_0 := null")}), "resets"),
    ("n1_rounds", "outer loop's reset dropped", lambda p: p.without({p.find(r"w_h_0 := null", 1)}), "resets"),
    ("n1_rounds", "outer loop's reset moved down", lambda p: p.moved(p.find(r"w_h_0 := null", 1), p.find(r"w_h_0 := v_n")), None),
    ("a1_last", "begin moved down", lambda p: p.moved(p.find(r"w_p_0 := v_n"), p.find(r"w_p_0 := v_n") + 2), "first statement"),
    ("a1_last", "invariant moved up", lambda p: p.moved(p.find(r"^\s*invariant acc\(PW"), p.find(r"^\s*invariant acc\(PW") - 1), "invariant"),
    ("a1_last", "entry moved behind the loop's rows", lambda p: p.moved(p.find(r"^\s*package .*w_h_0\), write\)$"), p.find(r"w_c_0 := v_n")), None),
    ("a1_last", "own wrapper row dropped", lambda p: p.without({p.find(r"forperm x: Ref \[PW")}), "wrapper"),
    ("a1_last", "own wand row dropped", lambda p: p.without({p.find(r"forperm a: Ref, b: Ref .*== v_n__0")}), "wand row"),
    ("a1_last", "end wand row dropped", lambda p: p.without({p.find(r"forperm a: Ref, b: Ref .*:: false")}), "wand"),
    ("a1_last", "end wrapper row dropped", lambda p: p.without({p.find(r"forperm x: Ref \[PW", -1)}), "wrapper"),
    ("a1_last", "K1 row dropped", lambda p: p.without({p.find(r"assert \(\(?w_h_0 != null")}), "K1 row"),
    ("a1_last", "K1 row's exemption widened", lambda p: p.with_line(p.find(r"assert \(\(?w_h_0 != null"), re.sub(r"assert \(.*\) ==> ", "assert ((w_h_0 != null) && (w_h_0 != v_n__0)) ==> ", p.lines[p.find(r"assert \(\(?w_h_0 != null")])), "exemption"),
    ("a1_last", "K1 row's antecedent false", lambda p: p.with_line(p.find(r"assert \(\(?w_h_0 != null"), re.sub(r"assert \(.*\) ==> ", "assert ((w_h_0 != null) && false) ==> ", p.lines[p.find(r"assert \(\(?w_h_0 != null")])), None),
    ("a1_last", "w_r's declaration dropped", lambda p: p.without({p.find(r"var w_r_0: Bool")}), "w_r"),
    ("a1_last", "w_r's declaration moved", lambda p: p.moved(p.find(r"var w_r_0: Bool"), p.find(r"var w_h_0: Ref")), "w_r"),
    ("a1_last", "w_r's reset dropped", lambda p: p.without({p.find(r"w_r_0 := false")}), "resets of w_r"),
    ("a1_last", "w_r reset to true", lambda p: p.with_line(p.find(r"w_r_0 := false"), "  w_r_0 := true"), None),
    ("n1_rounds", "w_r's reset in the outer loop dropped", lambda p: p.without({p.find(r"w_r_0 := false", 1)}), "resets of w_r"),
    ("a1_last", "w_r's setting dropped", lambda p: p.without({p.find(r"w_r_0 := true")}), "w_r := true"),
    ("a1_last", "w_r set to false at the entry", lambda p: p.with_line(p.find(r"w_r_0 := true"), "  w_r_0 := false"), None),
    ("a1_last", "w_r's setting moved above w_h", lambda p: p.moved(p.find(r"w_r_0 := true"), p.find(r"w_r_0 := true") - 1), "w_r := true"),
    ("a1_last", "w_r's setting moved behind the package", lambda p: p.moved(p.find(r"w_r_0 := true"), p.find(r"w_r_0 := true") + 1), "w_r := true"),
    ("a1_last", "the guard without w_r", lambda p: p.with_line(p.find(r"if \(w_r_0 && "), p.lines[p.find(r"if \(w_r_0 && ")].replace("w_r_0 && (", "").replace("> none))", "> none)")), "guard does not ask"),
    ("a1_last", "the guard with w_r negated", lambda p: p.with_line(p.find(r"if \(w_r_0 && "), p.lines[p.find(r"if \(w_r_0 && ")].replace("if (w_r_0", "if (!w_r_0")), None),
    ("a1_last", "a base row dropped", lambda p: p.without({p.find(r"assert forperm t: Ref \[t.tok\]")}), "beyond the walk"),
    ("a5_return", "a jump's fold loses its last row", lambda p: p.without({p.find(r"^\s*assert perm\(PL_node__0\(v_n__0\)\) >= write", 1)}), None),
]


def main(argv: list[str]) -> int:
    base = S / "edg-backend-c/spike-base"
    new = S / "edg-backend-c/spike-new"
    if len(argv) == 5 and argv[1] == "--base" and argv[3] == "--new":
        base, new = Path(argv[2]), Path(argv[4])
    OUT.mkdir(parents=True, exist_ok=True)
    failed = 0
    for n in NAMES:
        with_flag(new / f"{n}.vpr", OUT / f"{n}.vpr")
    new = OUT
    programs = {n: Program(base / f"{n}.vpr", new / f"{n}.vpr") for n in NAMES}
    counts = {"dropped": 0, "altered": 0}
    for name, p in programs.items():
        what, problems = U.invert(p.base, new / f"{name}.vpr")
        if problems:
            failed += 1
            print(f"FAIL {name}: not explained {problems[:3]}")
            continue
        inv = U.Inverse(p.lines, p.map)
        inv.run()
        for i in sorted(inv.drop):
            s = p.lines[i]
            if s.strip() in ("", "}"):
                continue  # a blank line or a closing brace: nothing to tell apart
            for kind, (ls, rows) in (("dropped", p.without({i})), ("altered", p.with_line(i, altered(s)))):
                if kind == "altered" and ls[i] == s + " ":
                    continue
                counts[kind] += 1
                if not p.check(ls, rows):
                    failed += 1
                    print(f"FAIL {name}: line {i + 1} {kind} is not reported: {s.strip()[:150]}")
    for name, mutant, f, must in NAMED:
        p = programs[name]
        ls, rows = f(p)
        assert ls != p.lines or rows != p.map, mutant
        problems = p.check(ls, rows)
        hit = [x for x in problems if must is None or must in x]
        print(f"{'ok  ' if hit else 'FAIL'} {name}, {mutant}: {(hit or problems or ['NOT reported'])[0][:170]}")
        failed += not hit
    print(f"{len(NAMES)} programs; {counts['dropped']} lines dropped, {counts['altered']} altered; {len(NAMED)} named mutants; {failed} failures")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
