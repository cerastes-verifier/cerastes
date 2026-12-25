#!/usr/bin/env python3
"""undepth_test.py [<deeper dir> <new dir>]: undepth.py over the planning's K1 programs without and with question 1420's change (every one must be explained), then over altered copies of the new side (every
one must be reported): every line of each method with a walk dropped and altered in turn, every map row's text and category altered, and the named mutants.  The directories default to
edg-backend-c/depth/{k1,new} (spike-vpr.sh over the two builds).  Writes under build/s14/s1/edg-backend-c/depth/test/."""
import re
import sys
from pathlib import Path

S = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(S / "tools"))
import undepth as D  # noqa: E402
from unwand_test import altered  # noqa: E402

OUT = S / "edg-backend-c/depth/test"
NAMES = ["a1_last", "a2_holder", "a3_tree", "a4_break", "a5_return", "a6_append", "a7_write", "c2_headread", "c3_dispose_after", "c4_two_walks", "n1_rounds"]


class Program:
    def __init__(self, deeper: Path, new: Path):
        self.deeper = deeper
        self.lines = new.read_text().split("\n")
        self.map = D.read_map(Path(str(new) + ".map"))

    def check(self, lines, rows, deeper=None) -> str | None:
        """The report of the altered file, None when it is accepted."""
        new = OUT / "mutant.vpr"
        new.write_text("\n".join(lines))
        with open(str(new) + ".map", "w") as f:
            for k in sorted(rows):
                for r in rows[k]:
                    f.write("\t".join([str(k), *r]) + "\n")
        try:
            D.check(deeper or self.deeper, new)
        except (D.Bad, ValueError) as e:
            return str(e)
        return None

    def without(self, idxs):
        keep = [i for i in range(len(self.lines)) if i not in idxs]
        return [self.lines[i] for i in keep], {n + 1: self.map[i + 1] for n, i in enumerate(keep) if i + 1 in self.map}

    def entry(self, i, column, f):
        rows = {k: [list(r) for r in v] for k, v in self.map.items()}
        rows[i + 1][0][column] = f(rows[i + 1][0][column])
        return self.lines, rows

    def walk_lines(self):
        return [i for name, body, walk in D.methods(self.lines) if walk for k in body for i in k.lines()]

    def folds(self):
        return [f for name, body, walk in D.methods(self.lines) if walk for f in D.folds_of(body)]

    def nested_blocks(self):
        out = []

        def scan(kids, a):
            for k in kids:
                v = D.nested(k, a)
                if v is not None:
                    out.append(k)
                    scan(k.kids, v)

        for f in self.folds():
            scan(f.node.kids, f.a)
        return out


def main(argv: list[str]) -> int:
    deeper, new = (Path(argv[1]), Path(argv[2])) if len(argv) == 3 else (S / "edg-backend-c/depth/k1", S / "edg-backend-c/depth/new")
    OUT.mkdir(parents=True, exist_ok=True)
    failed = 0
    counts = {"line dropped": 0, "line altered": 0, "map text": 0, "map category": 0, "one nested block dropped": 0, "nested block dropped with the row behind it": 0}
    programs = {n: Program(deeper / f"{n}.vpr", new / f"{n}.vpr") for n in NAMES}

    def expect(name, what, ls, rows, p, must=None):
        nonlocal failed
        report = p.check(ls, rows)
        if report is None or (must and must not in report):
            failed += 1
            print(f"FAIL {name}: {what}: {report or 'NOT reported'}")
        return report

    for name, p in programs.items():
        try:
            D.check(p.deeper, new / f"{name}.vpr")
        except (D.Bad, ValueError) as e:
            failed += 1
            print(f"FAIL {name}: not explained: {e}")
            continue
        for i in p.walk_lines():
            s = p.lines[i]
            if s.strip() in ("", "}"):
                continue
            counts["line dropped"] += 1
            expect(name, f"line {i + 1} dropped: {s.strip()[:100]}", *p.without({i}), p)
            a = altered(s)
            if a != s + " ":
                counts["line altered"] += 1
                ls = list(p.lines)
                ls[i] = a
                expect(name, f"line {i + 1} altered: {a.strip()[:100]}", ls, p.map, p)
            if i + 1 in p.map:
                counts["map text"] += 1
                expect(name, f"line {i + 1}'s map text altered", *p.entry(i, 5, lambda t: t.replace("node back", "node(s) back") if "node back" in t else t.replace("nodes back", "node back") if "nodes back" in t else t + "x"), p)
                counts["map category"] += 1
                expect(name, f"line {i + 1}'s map category altered", *p.entry(i, 1, lambda t: "internal" if t != "internal" else "leak"), p)
        for block in p.nested_blocks():
            counts["one nested block dropped"] += 1
            idxs = set(block.lines())
            expect(name, f"the nested block at line {block.idx + 1} dropped", *p.without(idxs), p)
            after = block.close + 1
            counts["nested block dropped with the row behind it"] += 1
            expect(name, f"the nested block at line {block.idx + 1} dropped with line {after + 1}", *p.without(idxs | {after}), p)

    # the sides swapped: the depth rises
    for name in ("a1_last", "a3_tree"):
        q = Program(new / f"{name}.vpr", deeper / f"{name}.vpr")
        report = q.check(q.lines, q.map)
        print(f"{'ok  ' if report and 'rises' in report else 'FAIL'} {name}, the sides swapped: {(report or 'NOT reported')[:150]}")
        failed += not (report and "rises" in report)
    # a method without a walk changes (its fold loses its nested block)
    name, hit = next((n, i) for n, p in programs.items() for _, body, walk in D.methods(p.lines) if not walk for k in body for i in k.lines() if p.lines[i].strip() not in ("", "}", "{"))
    p = programs[name]
    report = expect(name, "a line of a method without a walk dropped", *p.without({hit}), p)
    print(f"{'ok  ' if report else 'FAIL'} {name}, a line of a method without a walk dropped ({p.lines[hit].strip()[:60]}): {(report or '')[:150]}")
    for name, p in (("a1_last", programs["a1_last"]), ("c2_headread", programs["c2_headread"])):
        report = p.check(p.deeper.read_text().split("\n"), D.read_map(Path(str(p.deeper) + ".map")))
        print(f"{'ok  ' if report else 'FAIL'} {name}, the deeper file as new (nothing changed): {(report or 'NOT reported')[:150]}")
        failed += not report
    print(", ".join(f"{v} {k}" for k, v in counts.items()) + f"; {failed} failures")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
