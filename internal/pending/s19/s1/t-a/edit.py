#!/usr/bin/env python3
"""T-A: hand-edits of the base's emitted Viper, for MEASUREMENT only (they prove nothing about a program).
usage: edit.py in.vpr out.vpr [--name] [--bindmin] [--cap 'CELL=VAR' ...] [--nosum]
  --name     every inline amount of a call is assigned to a fresh Perm local before the first row that names it (plan item 1)
  --bindmin  each minimum of an amount's chain is a Perm local of its own (item 2; implies --name)
  --cap      inside every amount's definition `perm(CELL)` is replaced by a local holding min(perm(CELL), VAR) (items 3 and 4; implies --name)
  --nosum    the sum rows lose the terms between two different global block functions (item 5)
The edits are applied to every method body."""
import argparse, re, sys

ap = argparse.ArgumentParser()
ap.add_argument("src"); ap.add_argument("out")
ap.add_argument("--name", action="store_true"); ap.add_argument("--bindmin", action="store_true")
ap.add_argument("--cap", action="append", default=[]); ap.add_argument("--nosum", action="store_true")
ap.add_argument("--method", default=None); ap.add_argument("--ranges-only", action="store_true", dest="ro")
a = ap.parse_args()
if a.bindmin or a.cap:
    a.name = True
sys.setrecursionlimit(20000)
CALL = re.compile(r"^(\s*)(?:[\w]+(?:, [\w]+)* := )?(f_\w+)\((.*)\)$")


def split_args(s):
    out, d, last = [], 0, 0
    for i, c in enumerate(s):
        if c == "(":
            d += 1
        elif c == ")":
            d -= 1
        elif c == "," and d == 0:
            out.append(s[last:i]); last = i + 2
    out.append(s[last:])
    return out


class Expr:
    def __init__(self, s):
        self.s, st, self.m = s, [], {}
        for i, c in enumerate(s):
            if c == "(":
                st.append(i)
            elif c == ")":
                self.m[st.pop()] = i

    def top(self, i, j, tok):
        k = i
        while k < j:
            if self.s[k] == "(":
                k = self.m[k] + 1
                continue
            if self.s.startswith(tok, k):
                return k
            k += 1
        return -1

    def parse(self, i, j):
        """('min', L, R) for `(X < Y) ? X : Y`, else ('leaf', text)"""
        s = self.s
        if i < j and s[i] == "(" and self.m.get(i) == j - 1:
            inner = self.parse(i + 1, j - 1)
            return inner if inner[0] == "min" else ("leaf", s[i:j])
        q = self.top(i, j, " ? ")
        if q >= 0:
            c = self.top(q + 3, j, " : ")
            x, y = (q + 3, c), (c + 3, j)
            tx, ty = s[x[0]:x[1]], s[y[0]:y[1]]
            if c >= 0 and s[i:q] == "(%s < %s)" % (tx, ty):
                return ("min", self.parse(*x), self.parse(*y))
        return ("leaf", s[i:j])


def bound_min(expr, fresh, lines, decl, ind):
    """rewrite the minima of expr as locals; returns the text that stands for expr"""
    div = re.search(r" / \d+$", expr)
    body, tail = (expr[:div.start()], div.group(0)) if div else (expr, "")
    e = Expr(body)
    tree = e.parse(0, len(body))

    def walk(t):
        if t[0] == "leaf":
            return t[1]
        x, y = walk(t[1]), walk(t[2])
        n = fresh("mn")
        decl.append("  var %s: Perm" % n)
        lines.append("%s%s := ((%s < %s) ? %s : %s)" % (ind, n, x, y, x, y))
        return n

    if tree[0] != "min":
        return expr
    return walk(tree) + tail


def capped(expr, fresh, lines, decl, ind, caps):
    for cell, var in caps:
        pat = "perm(%s)" % cell
        if pat in expr:
            n = fresh("cap")
            decl.append("  var %s: Perm" % n)
            lines.append("%s%s := ((%s < %s) ? %s : %s)" % (ind, n, pat, var, pat, var))
            expr = expr.replace(pat, n)
    return expr


def rewrite(body):
    decl, count = [], {}

    def fresh(k):
        count[k] = count.get(k, 0) + 1
        return "%s__%d" % (k, count[k])

    caps = [c.split("=", 1) for c in a.cap]
    n, stats = 0, {"named": 0, "range": 0}
    start = 0
    while n < len(body):
        line = body[n]
        m = CALL.match(line)
        if m and a.name:
            ind = m.group(1)
            for arg in split_args(m.group(3)):
                if "perm(" not in arg:
                    continue
                first = next((q for q in range(start, n + 1) if arg in body[q]), None)
                if first is None:
                    continue
                name = fresh("amt")
                pre = []
                val = arg
                if a.cap and not a.ro:
                    val = capped(val, fresh, pre, decl, ind, caps)
                if a.bindmin:
                    val = bound_min(val, fresh, pre, decl, ind)
                decl.append("  var %s: Perm" % name)
                pre.append("%s%s := %s" % (ind, name, val))
                seg = [l.replace(arg, name) for l in body[first:n + 1]]
                body[first:n + 1] = pre + seg
                n += len(pre)
                stats["named"] += 1
            start = n + 1
        elif a.name:
            r = re.match(r"^(\s*)(t__\d+) := (.*perm\(lvloc.*)$", line)
            if r and (a.cap or a.bindmin):
                ind, name, val = r.groups()
                pre = []
                if a.cap:
                    val = capped(val, fresh, pre, decl, ind, caps)
                if a.bindmin:
                    val = bound_min(val, fresh, pre, decl, ind)
                body[n:n + 1] = pre + ["%s%s := %s" % (ind, name, val)]
                n += len(pre)
                stats["range"] += 1
        n += 1
    if a.nosum:
        g = r"lvloc\(block_of\(loc\(GB_\w+\(\), 0\)\)\)"
        term = re.compile(r" \+ \(\(%s == %s\) \? \(?\w+\)? : none\)" % (g, g))
        cnt = 0
        for i, l in enumerate(body):
            body[i], k = term.subn("", l)
            cnt += k
        stats["nosum"] = cnt
    return decl + body, stats


t = open(a.src).read().split("\n")
res, i = [], 0
total = {}
while i < len(t):
    l = t[i]
    if l.startswith("method "):
        res.append(l); i += 1
        while i < len(t) and t[i] != "{" and t[i] != "" :
            res.append(t[i]); i += 1
        if i >= len(t) or t[i] != "{":
            continue
        j = next(k for k in range(i, len(t)) if t[k] == "}")
        body = t[i + 1:j]
        nm = l.split()[1].split("(")[0]
        if a.method is None or a.method == nm:
            body, st = rewrite(body)
            for k, v in st.items():
                total[k] = total.get(k, 0) + v
        res += ["{"] + body
        i = j
        continue
    res.append(l); i += 1
open(a.out, "w").write("\n".join(res))
print(a.out.split("/")[-1], total, len(open(a.out).read()), "bytes")
