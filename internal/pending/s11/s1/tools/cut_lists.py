"""The lists cut by rule from the baseline (S11 step 5).
usage: cut_lists.py <base dir> <lists dir>
va-list.txt / va-selftest.txt: every program (self-test case) whose base Viper assigns a `tk_h..` ghost
(a line `tk_h<k>.. := ...`).
vb-prediction.txt, the narrowest rule read off item 19b: a program one of whose base files
  (a) has a token place (a `kt_` ghost), and
  (b) has, on a line of a loop's place (an `invariant`, an `if`, or the leak row `assert forperm`) that
      names a `.tok` slot (a token place) or quantifies over `loc(block_of(..), k)` (a heap array place),
      a block disjointness `(block_of(X) != block_of(Y))` that is not null-tested today (not the right side of
      `((O != null) ==> ...)`), whose other root Y is null-tested somewhere in that file (`Y != null`):
      an array and a global's own address are never compared with null (T-B: unchanged).
The written sites' rows (pure `assert`/`if (!(..))` with no `.tok` and no quantifier) are not counted."""
import re, sys
from collections import Counter
from pathlib import Path
base = Path(sys.argv[1]); lists = Path(sys.argv[2]); lists.mkdir(parents=True, exist_ok=True)

ASSIGN = re.compile(r"^\s*tk_h\w* := ", re.M)
KT = re.compile(r"\bkt_\w+")

def balanced(s, i):
    """index just past the parenthesis group that opens at s[i]"""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j + 1
    raise ValueError("unbalanced: " + s)

def disjointness(line):
    """(start, X, Y, tested) for each `(block_of(X) != block_of(Y))` of a line"""
    for m in re.finditer(r"\(block_of\(", line):
        e1 = balanced(line, m.start() + 1 + len("block_of"))
        if not line.startswith(" != block_of(", e1):
            continue
        k = e1 + len(" != block_of")
        e2 = balanced(line, k)
        if not line.startswith(")", e2):
            continue
        x = line[m.start() + len("(block_of("):e1 - 1]
        y = line[k + 1:e2 - 1]
        before = line[:m.start()]
        tested = before.endswith(" != null) ==> ")
        yield m.start(), x, y, tested

def vb_lines(text):
    for line in text.splitlines():
        if "block_of" not in line or not line.lstrip().startswith(("invariant ", "if ", "assert forperm ")):
            continue
        if ".tok" not in line and not ("forall" in line and "loc(block_of(" in line):
            continue
        for _, x, y, tested in disjointness(line):
            if not tested and f"({y} != null)" in text:
                yield line, x, y

def program(rel):
    return re.sub(r"\.c(?:\+\+)?\w+\.vpr$", "", rel)

vpr = base / "vpr"
va, vb, roots, anyd = set(), set(), Counter(), set()
for f in sorted(vpr.rglob("*.vpr")):
    t = f.read_text()
    p = program(f.relative_to(vpr).as_posix())
    if ASSIGN.search(t):
        va.add(p)
    if KT.search(t):
        if re.search(r"block_of\([^\n]*!= block_of\(", t):
            anyd.add(p)
        for line, x, y in vb_lines(t):
            vb.add(p)
            roots[(x.split("__")[0][:3], y.split("__")[0][:3])] += 1
st = sorted(f.name for f in (base / "st").glob("*.vpr") if ASSIGN.search(f.read_text()))
(lists / "va-list.txt").write_text("".join(x + "\n" for x in sorted(va)))
(lists / "va-selftest.txt").write_text("".join(x + "\n" for x in st))
(lists / "vb-prediction.txt").write_text("".join(x + "\n" for x in sorted(vb)))
print(f"va {len(va)}  va-selftest {len(st)}  vb {len(vb)}  (token-place files with any block disjointness: {len(anyd)})")
print("vb (X,Y) prefixes:", dict(roots))
