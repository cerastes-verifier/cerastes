#!/usr/bin/env python3
"""Step 6: the table.  Joins kind1.pickle (defined.py) and eval-*.pickle (eval.py).
Status per (pair, name): "fe" / "cc" (defined on that side only, in some unit), "value", "type", "type+value" (both define it, at
some unit), "text" (both define it, text differs and no type/value could be computed: functions-like and non-expressions),
"agree-textdiff" (kind 3), "same".  -> work/agg.pickle = (table, meta)."""
import ast, collections, pickle, re, sys
from common import *

STR = re.compile(r'"((?:\\.|[^"\\])*)"')
FUNCTION_CONTEXT = {"__ASSERT_FUNCTION", "__PRETTY_FUNCTION__"}


def literal_strings(x):
    """the characters of an expansion that is only string literals, else None"""
    parts = STR.findall(x)
    if parts and STR.sub("", x).strip() == "":
        return "".join(parts)
    return None


def status(r):
    if r["note"] == "same-closure":
        return "same"
    xf, xc = r["xf"], r["xc"]
    if isinstance(xf, tuple) or isinstance(xc, tuple):
        return "text-error"
    same = xf == xc
    a, b = literal_strings(xf), literal_strings(xc)
    if a is not None and b is not None:
        if a != b:
            return "value"
        return "same" if same else "agree-textdiff"
    if r["name"] in FUNCTION_CONTEXT:
        return "same" if same else "text"
    ct, ft, fv = r["ct"], r["ft"], r["fv"]
    if ct is None:
        return "same" if same else "text"
    if ft and "unrecognized GCC pragma" in ft:
        return "text"
    tbad = ft not in (None, "ok")
    vbad = fv not in (None, "ok")
    # a type the compiler prints that no program can spell
    if re.search(r"unnamed|anonymous|<lambda", ct):
        tbad = False
    # a position: its value is the probe's own line or file
    if same and re.search(r"__builtin_(LINE|FILE)\b", xf):
        return "same"
    # addresses of functions, complex values: no constant the check can state
    if vbad and ct.startswith("?") and "constant" in fv:
        vbad, fv = False, None
    # identical text whose type or value the check cannot state (a __float128 builtin, a function type hidden by a macro)
    if same and tbad and "is not a type name" in ft:
        tbad = False
    if same and vbad and "must have a constant value" in fv:
        vbad, fv = False, None
    if same and not tbad and not vbad:
        return "same"
    if tbad and vbad:
        return "type+value"
    if tbad:
        return "type"
    if vbad:
        return "value"
    if fv is None and not same:
        return "text"
    return "same" if same else "agree-textdiff"


def main():
    kind1, one_sided = pickle.loads((WORK / "kind1.pickle").read_bytes())
    table = collections.defaultdict(dict)   # name -> pair -> {status: {"units": set, "recs": [...]}}
    for n, d in kind1.items():
        for pair, sides in d.items():
            for side, us in sides.items():
                table[n].setdefault(pair, {})[side] = {"units": set(us), "rec": None}
    for pair in PAIRS:
        p = WORK / f"eval-{pair[0]}-{pair[1]}.pickle"
        if not p.exists():
            print("missing", p.name)
            continue
        for r in pickle.loads(p.read_bytes()):
            s = status(r)
            e = table[r["name"]].setdefault(pair, {}).setdefault(s, {"units": set(), "rec": None})
            e["units"].update(r["units"])
            if e["rec"] is None or unit_rank(r["unit"]) < unit_rank(e["rec"]["unit"]):
                e["rec"] = {k: r[k] for k in ("unit", "xf", "xc", "ct", "cv", "ft", "fv", "fn", "note", "fc", "cc")}
    (WORK / "agg.pickle").write_bytes(pickle.dumps(dict(table), protocol=pickle.HIGHEST_PROTOCOL))
    for pair in PAIRS:
        c = collections.Counter()
        for n, d in table.items():
            for s in d.get(pair, {}):
                c[s] += 1
        print(pair, dict(sorted(c.items())))


def unit_rank(u):
    return (u[1] != "", u[0] != "", len(u[0]), u)


if __name__ == "__main__":
    main()
