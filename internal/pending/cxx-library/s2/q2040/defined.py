#!/usr/bin/env python3
"""Step 3, kind 1: names defined on one side only.  -> work/kind1[-tag].pickle = {name: {pair: {"fe"|"cc": [units]}}},
plus the units where exactly one side of a pair reads the header.  usage: defined.py [--tag NAME]"""
import pickle, sys
from common import *


def load(tag, want):
    d = WORK / ("dump" + ("-" + tag if tag else ""))
    out = {}
    for r in want:
        p = d / f"{r}.pickle"
        if not p.exists():
            p = WORK / "dump" / f"{r}.pickle"
        out[r] = pickle.loads(p.read_bytes())
    return out


def main():
    tag = sys.argv[sys.argv.index("--tag") + 1] if "--tag" in sys.argv else ""
    pairs = [x for x in PAIRS if (WORK / "dump" / f"{x[1]}.pickle").exists() and ("--c" not in sys.argv or x[0] == "fe.c")]
    data = load(tag, {r for x in pairs for r in x})
    bi = pickle.loads((WORK / "builtins.pickle").read_bytes())
    hidden = {r: bi[r] - set(data[r][1][("", "")]) for r in data}
    kind1, one_sided = {}, {}
    for pair in pairs:
        f, c = pair
        _, rf = data[f]
        _, rc = data[c]
        for u in rf:
            a, b = rf[u], rc[u]
            if isinstance(a, str) or isinstance(b, str):
                if isinstance(a, str) != isinstance(b, str):
                    one_sided.setdefault(pair, {})[u] = ("fe fails: " + a) if isinstance(a, str) else ("cc fails: " + b)
                continue
            sa = a.keys() | hidden[f]
            sb = b.keys() | hidden[c]
            for side, names in (("fe", sa - sb), ("cc", sb - sa)):
                for n in names:
                    kind1.setdefault(n, {}).setdefault(pair, {}).setdefault(side, []).append(u)
    (WORK / f"kind1{'-' + tag if tag else ''}.pickle").write_bytes(pickle.dumps((kind1, one_sided)))
    print("kind-1 names", len(kind1))
    for pair in pairs:
        fe = sum(1 for n, d in kind1.items() if "fe" in d.get(pair, {}))
        cc = sum(1 for n, d in kind1.items() if "cc" in d.get(pair, {}))
        print(pair, "front end only", fe, "compiler only", cc, "units one side fails", len(one_sided.get(pair, {})))


if __name__ == "__main__":
    main()
