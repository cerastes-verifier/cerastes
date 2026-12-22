#!/usr/bin/env python3
"""V-A's line classifier (S11, record 0065 item 19 "Amended by S11"; il-analyst report 1 section 5).

usage: classify_va.py [--quiet] <base.vpr> <new.vpr>              one pair
       classify_va.py [--quiet] [--rename OLD=NEW ...] --dirs <base dir> <new dir>
                                                                   every *.vpr that differs
--dirs fails on a file only the base has, unless a --rename of test paths (`tests/a.c=tests/b.c`) pairs it
with the new test's file in the same mode; that pair is classified with OLD read as NEW in the base's map and
in nothing else.  A file only the new tree has (a new test) is listed.

A difference is accounted for only if no base line is removed or moved (the base's lines, the changed ones of
kinds 2 and 4 aside, are a subsequence of the new file's) and every other line is positively identified:

  1  a new line naming the cell place's own ghosts (kv_, kd_, vs_, ds_ of a tag that has a tk_)
  2  a changed line: another place's guard gains the conjunct (R != B)
  3  a new empty case split `if (C) { }` with B or block_of(B) as an operand
  4  a changed line: a read chain, framing disjunction or written atom's row gains one arm or conjunct
  5  a new separation row of a written owns_block site or written array part against the cell place

B is the variable (or its hb_ entry ghost) of a tag T for which the method assigns
`tk_T := perm(loc(block_of(B), (-1)).tok) > none` (in the base too); F is the field and lo/hi the value bounds
of T's range place in the base.  Anything else is unaccounted: the file fails.  Kind 5 is counted apart.
Exit status: 0 all accounted for, 1 something is not, 2 usage."""

import re
import sys
from pathlib import Path

# ---------------------------------------------------------------------------- expressions

TOKEN = re.compile(r"\s*(==>|<==>|&&|\|\||==|!=|<=|>=|::|:=|\\|[A-Za-z_$][A-Za-z0-9_$']*|\d+|[-+*/%!<>=.,()\[\]{}:?])")


class Unparsed(Exception):
    pass


def tokens(s):
    out = []
    i = 0
    s = s.rstrip()
    while i < len(s):
        m = TOKEN.match(s, i)
        if not m:
            raise Unparsed(s)
        out.append(m.group(1))
        i = m.end()
    return out


class Parser:
    def __init__(self, s):
        self.t = tokens(s)
        self.i = 0

    def peek(self):
        return self.t[self.i] if self.i < len(self.t) else None

    def next(self, want=None):
        tok = self.peek()
        if tok is None or (want is not None and tok != want):
            raise Unparsed(" ".join(self.t))
        self.i += 1
        return tok

    def expr(self):
        c = self.implies()
        if self.peek() == "?":
            self.next()
            a = self.expr()
            self.next(":")
            b = self.expr()
            return ("?:", c, a, b)
        return c

    def implies(self):
        a = self.binary(0)
        if self.peek() == "==>":
            self.next()
            return ("==>", a, self.implies())
        return a

    LEVELS = [("||",), ("&&",), ("==", "!=", "<", "<=", ">", ">="), ("+", "-"), ("*", "/", "%", "\\")]

    def binary(self, level):
        if level == len(self.LEVELS):
            return self.unary()
        a = self.binary(level + 1)
        while self.peek() in self.LEVELS[level]:
            op = self.next()
            a = (op, a, self.binary(level + 1))
        return a

    def unary(self):
        if self.peek() == "!":
            self.next()
            return ("!", self.unary())
        if self.peek() == "-":
            self.next()
            return ("neg", self.unary())
        return self.postfix()

    def postfix(self):
        a = self.atom()
        while self.peek() == ".":
            self.next()
            a = (".", a, self.next())
        return a

    def atom(self):
        tok = self.next()
        if tok == "(":
            e = self.expr()
            self.next(")")
            return e
        if tok.isdigit():
            return ("num", tok)
        if tok in ("forall", "forperm", "exists"):
            head = []
            while self.peek() != "::":
                head.append(self.next())
            self.next("::")
            triggers = []
            while self.peek() == "{":
                self.next()
                while True:
                    triggers.append(self.expr())
                    if self.peek() != ",":
                        break
                    self.next()
                self.next("}")
            return ("quant", tok, tuple(head), tuple(triggers), self.expr())
        if not re.match(r"[A-Za-z_$]", tok):
            raise Unparsed(" ".join(self.t))
        if tok == "old" and self.peek() == "[":
            self.next()
            label = self.next()
            self.next("]")
            self.next("(")
            e = self.expr()
            self.next(")")
            return ("old", label, e)
        if self.peek() == "(":
            self.next()
            args = []
            while self.peek() != ")":
                args.append(self.expr())
                if self.peek() == ",":
                    self.next()
            self.next(")")
            return ("call", tok, tuple(args))
        return ("id", tok)


def parse(s):
    p = Parser(s)
    e = p.expr()
    if p.peek() is not None:
        raise Unparsed(s)
    return e


def flat(op, e):
    if e[0] == op:
        return flat(op, e[1]) + flat(op, e[2])
    return [e]


def ident(n):
    return ("id", n)


NULL = ident("null")
NONE = ident("none")
WRITE = ident("write")


def block_of(e):
    return ("call", "block_of", (e,))


def offset_of(e):
    return ("call", "offset_of", (e,))


def perm(e):
    return ("call", "perm", (e,))


def mentions(e, x):
    if e == x:
        return True
    if isinstance(e, tuple):
        return any(mentions(c, x) for c in e if isinstance(c, tuple))
    return False


# ---------------------------------------------------------------------------- the cell tags of a method

TK = re.compile(r"^\s*tk_(h\w+?) := perm\(loc\(block_of\(([A-Za-z_]\w*)\), \(-1\)\)\.tok\) > none$")


class Tag:
    def __init__(self, name, b):
        self.name = name                  # h2__0
        self.bname = b                    # v_q__2 or hb_v_q__2__0
        self.b = ident(b)
        self.f = None                     # int, schar, ...
        self.lo = None
        self.hi = None

    def g(self, n):
        return ident(f"{n}_{self.name}")


def tags_of(base, new):
    base_set = set(base)
    out = {}
    for line in new:
        m = TK.match(line)
        if m and line in base_set:
            out[m.group(1)] = Tag(m.group(1), m.group(2))
    for t in out.values():
        k, loop = t.name.split("__", 1)
        kav = f"kav_{k}_0__{loop}"
        for line in base:
            m = re.search(r"acc\(loc\(block_of\(%s\), k\)\.v_(\w+), %s\)" % (re.escape(t.bname), kav), line)
            if m:
                t.f = m.group(1)
                break
        if t.f is None:
            continue
        cell = r"loc\(block_of\(%s\), k\)\.v_%s" % (re.escape(t.bname), t.f)
        for line in base:
            m = re.search(r"\(\((\(-?\d+\)|-?\d+) <= %s\) && \(%s <= (\(-?\d+\)|-?\d+)\)\)" % (cell, cell), line)
            if m:
                t.lo, t.hi = parse(m.group(1)), parse(m.group(2))
                break
    return {n: t for n, t in out.items() if t.f is not None}


def vf(t, e):
    return (".", e, "v_" + t.f)


def df(t, e):
    return (".", e, "d_" + t.f)


# ---------------------------------------------------------------------------- the cell place's guard

COMPARE = ("==", "!=", "<", "<=", ">", ">=")


def is_range_test(t, e):
    """a conjunction of comparisons one of which has B, block_of(B) or offset_of(B) as an operand"""
    items = flat("&&", e)
    mine = (t.b, block_of(t.b), offset_of(t.b))
    return all(i[0] in COMPARE or (i[0] == "!" and i[1][0] == "id") or i[0] == "id" for i in items) and any(
        i[0] in COMPARE and (i[1] in mine or i[2] in mine or any(mentions(i, m) for m in mine)) for i in items)


def is_extra(t, e):
    """a further conjunct of the guard G after (B != null) && (!tk_T)"""
    if e[0] == "!=":
        if e[1] == t.b:
            return e[2] != NULL
        return e[1] == block_of(t.b) and e[2][0] == "call" and e[2][1] == "block_of"
    if e[0] == "!":
        x = e[1]
        if x[0] == "id" and x[1].startswith("ad_"):
            return True
        return is_range_test(t, x)
    if e[0] == "==>":
        c = e[2]
        return c[0] == "!=" and c[1] == block_of(t.b) and c[2][0] == "call" and c[2][1] == "block_of"
    return False


def is_guard(t, items):
    return (len(items) >= 2 and items[0] == ("!=", t.b, NULL) and items[1] == ("!", t.g("tk"))
            and all(is_extra(t, i) for i in items[2:]))


def guarded(t, antecedent, tail):
    """antecedent is G followed by the conjuncts `tail`"""
    items = flat("&&", antecedent)
    n = len(tail)
    if n:
        if len(items) < n or items[-n:] != tail:
            return False
        items = items[:-n]
    return is_guard(t, items)


# ---------------------------------------------------------------------------- added lines (kinds 1, 3, 5)

def own_rows(t, keyword, e):
    """kinds 1c, 1d (assert forms), 1e, 1f: the rows that name T's ghosts"""
    if e[0] != "==>":
        return False
    a, c = e[1], e[2]
    b = t.b
    kv, kd, vs, ds = t.g("kv"), t.g("kd"), t.g("vs"), t.g("ds")
    # 1c acc
    if keyword == "invariant" and c == ("&&", ("call", "acc", (vf(t, b), kv)), ("call", "acc", (df(t, b), kd))):
        return guarded(t, a, [])
    # value
    if c == ("==", vf(t, b), vs):
        return (guarded(t, a, [(">", kv, NONE)]) or guarded(t, a, [("<", NONE, kv), ("<", kv, WRITE)]))
    # range
    if t.lo is not None and c == ("&&", ("<=", t.lo, vf(t, b)), ("<=", vf(t, b), t.hi)):
        return guarded(t, a, [(">", kv, NONE), (">", kd, NONE), df(t, b)])
    # flag
    if c == df(t, b):
        return guarded(t, a, [(">", kd, NONE), ds])
    # 1e hold rows of a written site
    for op, rhs in (("==", WRITE), (">", NONE)):
        if c == ("&&", (op, kv, rhs), (op, kd, rhs)):
            items = flat("&&", a)
            if len(items) < 3 or items[-1][0] != "==" or items[-1][2] != b:
                return False
            items = items[:-1]
            for i, x in enumerate(items):
                if x == ("!=", b, NULL):
                    return is_guard(t, items[i:])
            return False
    # 1f flag_follows: (v != null) && (!ad..) && (B != null) && offset && block && kd > none && ds
    if c[0] == "." and c[2] == "d_" + t.f and c[1][0] == "id":
        v = c[1]
        items = flat("&&", a)
        want = [("!=", b, NULL), ("==", offset_of(b), ("num", "0")), ("==", block_of(v), block_of(b)),
                (">", kd, NONE), ds]
        if len(items) < 7 or items[0] != ("!=", v, NULL) or items[-5:] != want:
            return False
        owner = items[1:-5]
        return all(x[0] == "!" and ((x[1][0] == "id" and x[1][1].startswith("ad_")) or x[1][0] in ("&&",) or
                                    is_range_test(t, x[1])) for x in owner)
    return False


def back_edge(t, e):
    """kind 1d: !((G) ==> (!((perm(B.v) < kv) || (perm(B.d) < kd))))"""
    if e[0] != "!" or e[1][0] != "==>":
        return False
    g, c = e[1][1], e[1][2]
    want = ("!", ("||", ("<", perm(vf(t, t.b)), t.g("kv")), ("<", perm(df(t, t.b)), t.g("kd"))))
    return c == want and guarded(t, g, [])


def separation(t, e):
    """kind 5: K ==> ((G) ==> (c != B)) or block_of(B) != block_of(first)"""
    if e[0] != "==>" or e[2][0] != "==>":
        return False
    g, c = e[2][1], e[2][2]
    if c[0] != "!=" or not guarded(t, g, []):
        return False
    if c[2] == t.b:
        return c[1] != NULL
    return c[1] == block_of(t.b) and c[2][0] == "call" and c[2][1] == "block_of"


def single_added(tags, line):
    """the kind of a one-line addition, or None"""
    s = line.strip()
    m = re.match(r"^var (kv|kd|vs|ds)_(\w+): (\w+)$", s)
    if m:
        g, name, ty = m.groups()
        return 1 if name in tags and ty == {"kv": "Perm", "kd": "Perm", "vs": "Int", "ds": "Bool"}[g] else None
    for t in tags.values():
        b, f = t.bname, t.f
        if s in (f"kv_{t.name} := perm({b}.v_{f})", f"kd_{t.name} := perm({b}.d_{f})", f"ds_{t.name} := false",
                 f"if (kv_{t.name} > none) {{ }}", f"if (kd_{t.name} > none) {{ }}"):
            return 1
    try:
        m = re.match(r"^(invariant|assert) (.*)$", s)
        if m:
            e = parse(m.group(2))
            for t in tags.values():
                if own_rows(t, m.group(1), e):
                    return 1
            for t in tags.values():
                if separation(t, e):
                    return 5
            return None
        m = re.match(r"^if \((.*)\) \{ \}$", s)
        if m:
            e = parse(m.group(1))
            for t in tags.values():
                if e[0] == "==" and {t.b, block_of(t.b)} & {e[1], e[2]}:
                    return 3
                if e[0] == "&&" and is_range_test(t, e):
                    return 3
            return None
    except Unparsed:
        return None
    return None


def block_added(tags, new, j):
    """(size, kind) of the added block of new lines at j, a list of candidates"""
    out = []
    if j >= len(new):
        return out
    k = single_added(tags, new[j])
    if k is not None:
        out.append((1, k))
    if j + 2 < len(new):
        head, mid, end = (new[j].strip(), new[j + 1].strip(), new[j + 2].strip())
        if end == "}":
            for t in tags.values():
                b, f, n = t.bname, t.f, t.name
                if (head, mid) in ((f"if (kd_{n} > none) {{", f"ds_{n} := {b}.d_{f}"),
                                   (f"if (kv_{n} > none) {{", f"vs_{n} := {b}.v_{f}")):
                    out.append((3, 1))
            m = re.match(r"^if \((.*)\) \{$", head)
            if m and mid == "assert false":
                try:
                    e = parse(m.group(1))
                except Unparsed:
                    return out
                if any(back_edge(t, e) for t in tags.values()):
                    out.append((3, 1))
                elif e[0] == "!" and any(separation(t, e[1]) for t in tags.values()):
                    out.append((3, 5))
    return out


# ---------------------------------------------------------------------------- changed lines (kinds 2, 4)

def cell_arm(tags, items, kind_ghost, x=None):
    """the tag whose arm condition [!tk_T, X == B, <ghost> > none] items are, and X, else None"""
    if len(items) != 3:
        return None
    for t in tags.values():
        if items[0] == ("!", t.g("tk")) and items[1][0] == "==" and items[1][2] == t.b and \
                items[2] == (">", t.g(kind_ghost), NONE) and (x is None or items[1][1] == x):
            return t, items[1][1]
    return None


def apart_receiver(tags, items, e):
    """(R != B): R a receiver whose root the chain `items` tests for null, B a cell tag's"""
    if e[0] != "!=" or e[2] == NULL:
        return None
    for t in tags.values():
        if e[2] == t.b and e[1] != t.b:
            if any(i[0] == "!=" and i[2] == NULL and i[1][0] == "id" and mentions(e[1], i[1]) for i in items):
                return t.name
    return None


def match(tags, a, b, used):
    """whether the new expression b is the base a with kind 2/4 additions; `used` collects the kinds"""
    if a == b:
        return True
    # kind 4: an arm of a read chain
    if b[0] == "?:":
        cond = flat("&&", b[1])
        for ghost, field in (("kv", vf), ("kd", df)):
            hit = cell_arm(tags, cond, ghost)
            if hit and b[2] == field(hit[0], hit[1]):
                trial = set()
                if match(tags, a, b[3], trial):
                    used.update(trial)
                    used.add(4)
                    return True
    # kind 4: a disjunct of a framing assert
    if b[0] == "||" or a[0] == "||":
        bs = flat("||", b)
        rest = [x for x in bs if not cell_arm(tags, flat("&&", x), "kv")]
        added = len(bs) - len(rest)
        base_items = flat("||", a)
        if added and len(rest) == len(base_items):
            trial = set()
            if all(match(tags, x, y, trial) for x, y in zip(base_items, rest)):
                used.update(trial)
                used.add(4)
                return True
        if not added and len(bs) == len(base_items) and len(bs) > 1:
            trial = set()
            if all(match(tags, x, y, trial) for x, y in zip(base_items, bs)):
                used.update(trial)
                return True
    # kinds 2 and 4: conjuncts
    if b[0] == "&&" or a[0] == "&&":
        bs = flat("&&", b)
        base_items = flat("&&", a)
        if match_conjuncts(tags, base_items, bs, used):
            return True
    if a[0] != b[0] or len(a) != len(b):
        return False
    trial = set()
    for x, y in zip(a[1:], b[1:]):
        if not match_child(tags, x, y, trial):
            return False
    used.update(trial)
    return True


def match_child(tags, x, y, used):
    if isinstance(x, str) or isinstance(y, str):
        return x == y
    if x and isinstance(x[0], tuple):
        return len(x) == len(y) and all(match_child(tags, p, q, used) for p, q in zip(x, y))
    if not x or not y:
        return x == y
    return match(tags, x, y, used)


def match_conjuncts(tags, base_items, new_items, used):
    """new = base with extra conjuncts (kind 2: one (R != B) per tag; kind 4: a written atom's row)"""
    if len(new_items) < len(base_items):
        return False
    i = 0
    trial = set()
    seen = set()
    for y in new_items:
        if i < len(base_items):
            t2 = set()
            if match(tags, base_items[i], y, t2) and base_items[i][0] != "&&":
                trial.update(t2)
                i += 1
                continue
        name = apart_receiver(tags, new_items, y)
        if name is not None and name not in seen:
            seen.add(name)
            trial.add(2)
            continue
        if y[0] == "==>" and y[2][0] == "!=" and any(
                y[2][2] == t.b and guarded(t, y[1], []) for t in tags.values()):
            trial.add(4)
            continue
        return False
    if i != len(base_items) or len(new_items) == len(base_items):
        return False
    used.update(trial)
    return True


HEADS = [
    (re.compile(r"^(invariant |assert forperm (?=)|assert |ensures |requires )(.*)$"), 1, 2, ""),
    (re.compile(r"^(if \()(.*)(\) \{( \})?)$"), 1, 2, 3),
    (re.compile(r"^([A-Za-z_]\w* := )(.*)$"), 1, 2, ""),
]


def split_statement(line):
    indent = len(line) - len(line.lstrip())
    s = line.strip()
    if s.startswith("assert forperm "):
        return (indent, "assert ", s[len("assert "):], "")
    for rx, hg, eg, sg in HEADS:
        m = rx.match(s)
        if m:
            return (indent, m.group(hg), m.group(eg), m.group(sg) if sg else "")
    return None


def changed_pair(tags, a, b):
    """the kinds of the changed line b against the base line a, or None"""
    x, y = split_statement(a), split_statement(b)
    if x is None or y is None or (x[0], x[1], x[3]) != (y[0], y[1], y[3]):
        return None
    try:
        ea, eb = parse(x[2]), parse(y[2])
    except Unparsed:
        return None
    used = set()
    if ea != eb and match(tags, ea, eb, used) and used:
        return frozenset(used)
    return None


# ---------------------------------------------------------------------------- alignment

TOP = re.compile(r"^(method|function|predicate|domain|field|define)\b")


def segments(lines):
    out = [[]]
    for l in lines:
        if TOP.match(l):
            out.append([])
        out[-1].append(l)
    return out


INF = float("inf")


def align(tags, base, new):
    """(counts, pairs (base index, new index), None) for a complete accounting, else (None, None, message)"""
    n, m = len(base), len(new)
    d = m - n
    if d < 0:
        return None, None, f"the new segment is {-d} lines shorter than the base"
    added = [block_added(tags, new, j) for j in range(m)]
    pair = {}

    def pairing(i, j):
        if base[i] == new[j]:
            return (0, frozenset())
        if (i, j) not in pair:
            k = changed_pair(tags, base[i], new[j])
            pair[(i, j)] = None if k is None else (1, k)
        return pair[(i, j)]

    best = {}
    for i in range(n, -1, -1):
        for j in range(min(i + d, m), i - 1, -1):
            if i == n and j == m:
                best[(i, j)] = (0, None)
                continue
            v = (INF, None)
            if i < n and j < m:
                p = pairing(i, j)
                if p is not None and (i + 1, j + 1) in best:
                    c = best[(i + 1, j + 1)][0] + p[0]
                    if c < v[0]:
                        v = (c, ("pair", p[1]))
            if j < m:
                for size, kind in added[j]:
                    if (i, j + size) in best:
                        c = best[(i, j + size)][0]
                        if c < v[0]:
                            v = (c, ("add", size, kind))
            if v[0] != INF:
                best[(i, j)] = v
    if (0, 0) not in best:
        return None, None, "no complete accounting"
    counts = {1: 0, 2: 0, 3: 0, 4: 0, 5: 0}
    i = j = 0
    pairs = []
    while (i, j) != (n, m):
        step = best[(i, j)][1]
        if step[0] == "pair":
            pairs.append((i, j))
            for k in step[1]:
                counts[k] += 1
            i += 1
            j += 1
        else:
            counts[step[2]] += step[1]
            j += step[1]
    return counts, pairs, None


def unaccounted(tags, base, new):
    """the lines of the hunks of a plain diff that nothing identifies (for the report of a failure)"""
    import difflib
    out = []
    sm = difflib.SequenceMatcher(a=base, b=new, autojunk=False)
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            continue
        used_b = set()
        j = j1
        rest_new = []
        while j < j2:
            cand = block_added(tags, new, j)
            if cand:
                j += max(size for size, _ in cand)
                continue
            rest_new.append(j)
            j += 1
        for j in rest_new:
            hit = next((i for i in range(i1, i2) if i not in used_b and changed_pair(tags, base[i], new[j])), None)
            if hit is None:
                out.append(f"new:{j + 1}: {new[j]}")
            else:
                used_b.add(hit)
        out += [f"base:{i + 1} (no line of the new file for it): {base[i]}" for i in range(i1, i2) if i not in used_b]
    return out


# a self-test case's Viper quotes its expected lines in comments, which move with the file
EXPECT = re.compile(r"^(\s*// expect: .* @ L)(\d+)$")


def strip_expects(lines):
    """(lines with the expected line numbers cut, {line index: that number})"""
    out, numbers = [], {}
    for k, l in enumerate(lines):
        m = EXPECT.match(l)
        if m:
            numbers[k] = int(m.group(2))
            l = m.group(1)
        out.append(l)
    return out, numbers


def map_problems(base_map, new_map, moved):
    """every base row is at its line's new place with the same text; a new row belongs to an added line"""
    from collections import Counter

    def rows(text):
        return Counter((int(l.split("\t", 1)[0]), l.split("\t", 1)[1]) for l in text.splitlines())

    old, new = rows(base_map), rows(new_map)
    want = Counter()
    for (n, rest), c in old.items():
        if n - 1 not in moved:
            return [f"map row of base line {n}: no new line for it"]
        want[(moved[n - 1] + 1, rest)] += c
    images = {j + 1 for j in moved.values()}
    out = [f"map: base row missing at new line {n}: {rest[:120]}" for (n, rest) in (want - new)]
    out += [f"map: added row on a line of the base: new line {n}: {rest[:120]}" for (n, rest) in (new - want)
            if n in images]
    return out


def classify(base_text, new_text, base_map=None, new_map=None):
    """(counts, problems)"""
    base, base_at = strip_expects(base_text.splitlines())
    new, new_at = strip_expects(new_text.splitlines())
    bs, ns = segments(base), segments(new)
    total = {1: 0, 2: 0, 3: 0, 4: 0, 5: 0}
    if len(bs) != len(ns) or [s[:1] for s in bs] != [s[:1] for s in ns]:
        return total, ["the top-level declarations differ"]
    problems = []
    moved = {}
    oa = ob = 0
    for a, b in zip(bs, ns):
        start_a, start_b = oa, ob
        oa, ob = oa + len(a), ob + len(b)
        if a == b:
            moved.update({start_a + k: start_b + k for k in range(len(a))})
            continue
        tags = tags_of(a, b)
        counts, pairs, why = align(tags, a, b)
        if counts is not None:
            moved.update({start_a + i: start_b + j for i, j in pairs})
        if counts is None:
            head = (a[0] if a else "")[:80]
            problems.append(f"segment `{head}` (cell tags: {sorted(tags) or 'none'}): {why}")
            problems += unaccounted(tags, a, b)
        else:
            for k in total:
                total[k] += counts[k]
    if not problems:
        for k, n in base_at.items():
            # line numbers are 1-based: the expected line must be where the base's line moved to
            if moved.get(n - 1, -1) + 1 != new_at.get(moved.get(k, -1)):
                problems.append(f"the expected line @ L{n} (header line {k + 1}) did not move with its line")
        if sorted(new_at) != sorted(moved.get(k, -1) for k in base_at):
            problems.append("an expected line was added or removed")
    if not problems and base_map is not None:
        problems += map_problems(base_map, new_map, moved)
    return total, problems


def report(name, counts, problems, quiet):
    text = " ".join(f"k{k}={v}" for k, v in counts.items())
    if problems:
        print(f"FAIL {name}: {text}")
        for p in problems:
            print("    " + p[:600])
    elif not quiet:
        print(f"ok   {name}: {text}")
    if counts[5]:
        print(f"KIND5 {name}: {counts[5]} line(s)")


def program_of(rel):
    return re.sub(r"\.c(?:\+\+)?\w+\.vpr$", "", rel)


def renamed(rel, renames):
    """the new tree's name of the base file `rel` under a rename, or None"""
    test = program_of(rel)
    return renames[test] + rel[len(test):] if test in renames else None


def pair_dirs(base, new, renames):
    """(pairs (name, base file, new file, rename or None), problems, names only in the new tree)"""
    old = {f.relative_to(base).as_posix() for f in base.rglob("*.vpr")}
    now = {f.relative_to(new).as_posix() for f in new.rglob("*.vpr")}
    pairs, problems, used, targets = [], [], set(), set()
    for rel in sorted(old):
        to = renamed(rel, renames)
        if to is not None:
            test = program_of(rel)
            used.add(test)
            if rel in now:
                problems.append(f"{rel}: renamed by --rename, but the new tree still has it")
            elif to in old:
                problems.append(f"{rel}: its new name {to} is a file of the base")
            elif to not in now:
                problems.append(f"{rel}: its new name {to} is not in the new tree")
            else:
                targets.add(to)
                pairs.append((f"{rel} -> {to}", base / rel, new / to, (test, renames[test])))
        elif rel not in now:
            problems.append(f"{rel}: only in the base")
        else:
            f, g = base / rel, new / rel
            maps = [Path(str(x) + ".map") for x in (f, g)]
            if (f.read_bytes() != g.read_bytes() or maps[0].exists() != maps[1].exists()
                    or maps[0].exists() and maps[0].read_bytes() != maps[1].read_bytes()):
                pairs.append((rel, f, g, None))
    problems += [f"--rename {name}: the base has no file of it" for name in sorted(set(renames) - used)]
    return pairs, problems, sorted(now - old - targets)


def main(argv):
    quiet = "--quiet" in argv
    argv = [a for a in argv if a != "--quiet"]
    renames = {}
    while "--rename" in argv:
        k = argv.index("--rename")
        if k + 1 >= len(argv) or argv[k + 1].count("=") != 1:
            print(__doc__, file=sys.stderr)
            return 2
        old, to = argv[k + 1].split("=")
        renames[old] = to
        del argv[k:k + 2]
    broken, added = [], []
    if len(argv) == 3 and argv[0] == "--dirs":
        base, new = Path(argv[1]), Path(argv[2])
        pairs, broken, added = pair_dirs(base, new, renames)
    elif len(argv) == 2 and not renames:
        pairs = [(argv[1], Path(argv[0]), Path(argv[1]), None)]
    else:
        print(__doc__, file=sys.stderr)
        return 2
    bad = 0
    sums = {1: 0, 2: 0, 3: 0, 4: 0, 5: 0}
    programs = set()
    for name, f, g, rename in pairs:
        maps = [Path(str(x) + ".map") for x in (f, g)]
        if maps[0].exists() != maps[1].exists():
            counts, problems = classify(f.read_text(), g.read_text())
            problems = problems + ["one side has a .map, the other has not"]
        elif maps[0].exists():
            base_map = maps[0].read_text()
            if rename is not None:
                base_map = base_map.replace(rename[0], rename[1])
            counts, problems = classify(f.read_text(), g.read_text(), base_map, maps[1].read_text())
        else:
            counts, problems = classify(f.read_text(), g.read_text())
        report(name, counts, problems, quiet)
        bad += bool(problems)
        programs.add(program_of(name.split(" -> ")[0]))
        for k in sums:
            sums[k] += counts[k]
    for p in broken:
        print(f"FAIL {p}")
    for name in added:
        print(f"new  {name}")
    print(f"{len(pairs)} file(s) of {len(programs)} program(s) compared, {bad + len(broken)} failing, "
          f"{len(added)} only new; accounted lines: " + " ".join(f"k{k}={v}" for k, v in sums.items()))
    return 1 if bad or broken else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
