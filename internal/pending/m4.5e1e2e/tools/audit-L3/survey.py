# usage: python3 -B survey.py <dir>...: the kinds of three-binder rows over a matrix leaf of an array of structures (shape (ii)) in body lines, by keyword and normalized skeleton
import sys, re, collections
from pathlib import Path
kinds = collections.Counter(); ex = {}
T3 = re.compile(r"loc\(member\(loc\(member\(loc\(block_of\((\w+)\), k\), (\d+)\), j\), 0\), l\)")
for d in sys.argv[1:]:
    for f in sorted(Path(d).rglob("*.vpr")):
        if f.name.startswith("._"): continue
        txt = f.read_text().split("\n")
        if not any("alloc_arr_struct" in l and "method" in l for l in txt): continue
        for i, l in enumerate(txt, 1):
            s = l.strip()
            m = re.match(r"^(invariant|assert|exhale|inhale|assume|requires|ensures)\s+(.*)$", s)
            if not m or "forall k: Int, j: Int, l: Int" not in s: continue
            if s.startswith(("requires", "ensures")) and "block_of(r)" in s: continue
            sk = T3.sub("CELL", m.group(2))
            sk = re.sub(r"\b\d+\b", "N", sk)
            sk = re.sub(r"old\[\w+\]", "old[L]", sk)
            sk = re.sub(r"\b(v|d)_[\w$']+", r"\1_T", sk)
            sk = re.sub(r"\bkl_\w+|\bk_\w+__\d+", "AMT", sk)
            key = (m.group(1), sk)
            kinds[key] += 1
            ex.setdefault(key, f"{f}:{i}")
for (kw, sk), n in sorted(kinds.items(), key=lambda x: -x[1]):
    print(f"{n:6} {kw:10} {sk[:400]}\n         e.g. {ex[(kw, sk)]}")
