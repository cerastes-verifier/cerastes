#!/usr/bin/env python3
"""T-S / T-C tool (M4.5e1f): set the least statement (plan section 3 item 1) into emitted Viper.

  minform.py IN OUT [--mode inhale|witness|smoke] [--copy] [--inner-only] [--count N] [--probe I]

inhale   one tagged `inhale` per (first slot, field), directly before the amount's binding, `perm(F.f)` replaced by `lm__<n>`
witness  the same locals, assigned the smallest of the written-out `perm` terms and its slot, then the two asserts of the witness check
         (needs a range of literal size, or --count N)
smoke    inhale plus `assert !(C > 0)` (`!(g && C > 0)` under a guard) after statement number I (--probe)
--copy   the statement of an array copy: the binding of `rd` in front of a `copy_arr_*` call, over the bound first slot

Writes OUT and OUT.origin (new line -> base line, 0 for a new line).  Fails when no first slot is rewritten."""
import argparse
import itertools
import re
import sys

TAG = "// cerastes:inhale-ok the least share over a range (record 0081 item 1)"


def close_of(s, i):
    """index of the paren closing s[i] == '('"""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j
    raise ValueError("unbalanced: " + s[i:i + 80])


def open_of(s, j):
    d = 0
    for i in range(j, -1, -1):
        if s[i] == ")":
            d += 1
        elif s[i] == "(":
            d -= 1
            if d == 0:
                return i
    raise ValueError("unbalanced")


ROW = re.compile(r"^(\s*)assert forall ([\w: ,]+?) :: \{ (.*) \} (\(.*)$")


def parse_row(line):
    """a marked row `assert forall B :: { T } RANGE ==> acc(R.f[, A])` -> dict, else None"""
    m = ROW.match(line)
    if not m:
        return None
    ind, binders, trig, rest = m.groups()
    e = close_of(rest, 0)
    rng = rest[:e + 1]
    tail = rest[e + 1:]
    if not tail.startswith(" ==> acc("):
        return None
    a = tail.index("acc(") + 3
    inner = tail[a + 1:close_of(tail, a)]
    d = 0
    cut = len(inner)
    for i, c in enumerate(inner):
        d += c == "("
        d -= c == ")"
        if c == "," and d == 0:
            cut = i
            break
    place = inner[:cut]
    recv, field = place.rsplit(".", 1)
    if not re.match(r"(v|d)_\w+$", field):
        return None
    names = [b.split(":")[0].strip() for b in binders.split(",")]
    bounds = {}
    for n in names:
        i = rng.find(" <= %s)" % n)
        assert i >= 0, (n, rng)
        lo = rng[open_of(rng, i + len(" <= %s)" % n) - 1) + 1:i]
        j = rng.find("(%s < " % n)
        assert j >= 0, (n, rng)
        hi = rng[j + len("(%s < " % n):close_of(rng, j)]
        bounds[n] = (lo, hi)
    return {"ind": ind, "binders": binders, "names": names, "trig": trig, "range": rng, "recv": recv,
            "field": field, "bounds": bounds}


def count_of(lo, hi):
    if lo == "0":
        return hi
    assert hi.startswith("(" + lo + " + "), (lo, hi)
    return hi[len(lo) + 4:-1]


def sub(text, mapping):
    for n, v in mapping.items():
        text = re.sub(r"\b%s\b" % n, lambda _: v, text)
    return text


def unparen(t):
    """`(offset_of(p) + t__4)` as an argument is printed without its outer parentheses"""
    return t[1:-1] if t.startswith("(") and close_of(t, 0) == len(t) - 1 else t


def first_slot(row):
    return sub(row["recv"], {n: unparen(row["bounds"][n][0]) for n in row["names"]})


def methods(lines):
    """(start, end) index pairs of method bodies"""
    starts = [i for i, l in enumerate(lines) if re.match(r"(method|function|predicate|domain) ", l)]
    return [(s, (starts[k + 1] if k + 1 < len(starts) else len(lines))) for k, s in enumerate(starts)]


def guard_of(lines, idx):
    """the condition of the innermost `if` around line idx, else None"""
    ind = len(lines[idx]) - len(lines[idx].lstrip())
    for i in range(idx - 1, -1, -1):
        l = lines[i]
        li = len(l) - len(l.lstrip())
        if l.strip() and li < ind:
            m = re.match(r"\s*if \((.*)\) \{$", l)
            return m.group(1) if m else None
    return None


class Statement:
    def __init__(self, n, ind, row, count, guard):
        self.n, self.ind, self.row, self.count, self.guard = n, ind, row, count, guard
        self.lm = "lm__%d" % n
        self.witness = {nm: ("lw__%d" % n if i == 0 else "lw%s__%d" % (nm, n)) for i, nm in enumerate(row["names"])}

    def declarations(self):
        out = ["%svar %s: Perm" % (self.ind, self.lm)]
        out += ["%svar %s: Int" % (self.ind, self.witness[nm]) for nm in self.row["names"]]
        return out

    def recv_at(self, mapping):
        return sub(self.row["recv"], mapping)

    def inhale(self):
        r = self.row
        bound = "(forall %s :: { %s } %s ==> (%s <= perm(%s.%s)))" % (r["binders"], r["trig"], r["range"], self.lm,
                                                                    r["recv"], r["field"])
        wit = "(%s && (%s == perm(%s.%s)))" % (sub(r["range"], self.witness), self.lm, self.recv_at(self.witness),
                                               r["field"])
        return "%sinhale (%s > 0) ==> (%s && %s) %s" % (self.ind, self.count, bound, wit, TAG)

    def terms(self, count):
        r = self.row
        axes = []
        for i, nm in enumerate(r["names"]):
            lo, hi = r["bounds"][nm]
            size = int(count) if i == 0 else int(count_of(lo, hi))
            axes.append([("%s" % v if lo == "0" else "%s + %d" % (lo, v)) for v in range(size)])
        for combo in itertools.product(*axes):
            yield dict(zip(r["names"], combo))

    def witness_lines(self, count):
        r = self.row
        ind = self.ind
        ts = list(self.terms(count))
        out = []
        first = ts[0]
        out.append("%s%s := perm(%s.%s)" % (ind, self.lm, self.recv_at(first), r["field"]))
        for nm in r["names"]:
            out.append("%s%s := %s" % (ind, self.witness[nm], first[nm]))
        for t in ts[1:]:
            val = "perm(%s.%s)" % (self.recv_at(t), r["field"])
            out.append("%sif (%s < %s) {" % (ind, val, self.lm))
            out.append("%s  %s := %s" % (ind, self.lm, val))
            for nm in r["names"]:
                out.append("%s  %s := %s" % (ind, self.witness[nm], t[nm]))
            out.append("%s}" % ind)
        havoc = {nm: "k0%s__%d" % (nm, self.n) for nm in r["names"]}
        out += ["%svar %s: Int" % (ind, v) for v in havoc.values()]
        out.append("%sassert %s ==> (%s <= perm(%s.%s)) // witness-check bound" % (
            ind, sub(r["range"], havoc), self.lm, self.recv_at(havoc), r["field"]))
        out.append("%sassert %s && (%s == perm(%s.%s)) // witness-check witness" % (
            ind, sub(r["range"], self.witness), self.lm, self.recv_at(self.witness), r["field"]))
        return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--mode", default="inhale", choices=["inhale", "witness", "smoke"])
    ap.add_argument("--copy", action="store_true")
    ap.add_argument("--inner-only", action="store_true", help="element atoms: leaves with an inner binder only")
    ap.add_argument("--count")
    ap.add_argument("--probe", type=int, default=0)
    a = ap.parse_args()
    lines = open(a.src).read().split("\n")
    rewrites = {}  # line index -> (list of statements, new line)
    n = 0
    for s, e in methods(lines):
        rows = [(i, parse_row(lines[i])) for i in range(s, e)]
        rows = [(i, r) for i, r in rows if r]
        counter = 0
        for i in range(s, e):
            line = lines[i]
            if not re.match(r"\s*t__\d+ := ", line):
                continue
            stmts = []
            new = line
            if a.copy:
                m = re.match(r"(\s*)(t__\d+) := .*perm\((t__\d+)\.v_(\w+)\)", line)
                if not m or not any(re.search(r"copy_arr_\w+\(.*, %s\)" % m.group(2), lines[j]) for j in range(i, e)):
                    continue
                call = next(lines[j] for j in range(i, e) if re.search(r"copy_arr_\w+\(.*, %s\)" % m.group(2), lines[j]))
                cnt = re.search(r"copy_arr_\w+\(\s*t__\d+, t__\d+, (\w+), ", call).group(1)
                ind, src_slot, ty = m.group(1), m.group(3), m.group(4)
                for fld in ("v_" + ty, "d_" + ty):
                    recv = "loc(block_of(%s), k)" % src_slot
                    row = {"ind": ind, "binders": "k: Int", "names": ["k"], "trig": recv,
                           "range": "((0 <= k) && (k < %s))" % cnt, "recv": recv, "field": fld,
                           "bounds": {"k": ("0", cnt)}}
                    st = Statement(counter, ind, row, cnt, None)
                    counter += 1
                    stmts.append(st)
                    new = new.replace("perm(%s.%s)" % (src_slot, fld), st.lm)
            else:
                for j, row in rows:
                    if j < i or (a.inner_only and len(row["names"]) == 1):
                        continue
                    key = "perm(%s.%s)" % (first_slot(row), row["field"])
                    if key not in new:
                        continue
                    ind = re.match(r"\s*", line).group(0)
                    nm = row["names"][0]
                    cnt = count_of(*row["bounds"][nm])
                    st = Statement(counter, ind, row, cnt, guard_of(lines, j))
                    counter += 1
                    stmts.append(st)
                    new = new.replace(key, st.lm)
            if stmts:
                rewrites[i] = (stmts, new)
    if not rewrites:
        sys.exit(a.src + ": no first slot rewritten")
    out, origin = [], []
    idx = 0
    for i, line in enumerate(lines):
        if i in rewrites:
            stmts, new = rewrites[i]
            for st in stmts:
                block = st.declarations()
                if a.mode == "witness":
                    count = a.count if not st.count.isdigit() else st.count
                    assert count, "--count is needed for a symbolic count (%s)" % st.count
                    block += st.witness_lines(count)
                else:
                    block.append(st.inhale())
                    if a.mode == "smoke" and idx == a.probe:
                        cond = "%s > 0" % st.count
                        if st.guard:
                            cond = "(%s) && (%s > 0)" % (st.guard, st.count)
                        block.append("%sassert !(%s) // smoke probe" % (st.ind, cond))
                idx += 1
                out += block
                origin += [0] * len(block)
            out.append(new)
            origin.append(i + 1)
            continue
        out.append(line)
        origin.append(i + 1)
    open(a.dst, "w").write("\n".join(out))
    open(a.dst + ".origin", "w").write("\n".join(map(str, origin)))
    print("%s: %d statement(s)" % (a.dst, idx))


main()
