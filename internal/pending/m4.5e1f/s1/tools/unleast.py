#!/usr/bin/env python3
"""unleast.py NEW_TREE BASE_TREE [--list FILE] | unleast.py IN.vpr OUT.vpr

The inverse of record 0081 item 1's statement (plan section 3 T-U): removes each least statement and puts `perm(F.f)` back
for every occurrence of its `lm__<n>` in the next binding, F being the leaf receiver at the range's lower bound with 0 for
the inner binders (for a copy, whose binding is exactly the lesser of two `lm`s: the bound first slot itself), and restores
the map's Viper line column and, in a self-test file, the header's `@ L<n>`.  It refuses any text it does not account for:
an `inhale` or `assume` that is not the last line of a least statement of exactly the plan's form, an `lm`/`lw` name outside
its statement and its one binding, a statement with no binding or a binding that does not use every `lm`, a map row on a
removed line."""

from __future__ import annotations

import re
import sys

import invcommon
from invcommon import Refused

RECORD = "0081"
TAG = f"// cerastes:inhale-ok the least share over a range (record {RECORD} item 1)"
VAR_LM = re.compile(r"^( *)var (lm__(\d+)): Perm$")
INNER = re.compile(r"^( *)var (lw([jl])__(\d+)): Int$")
NAMES = re.compile(r"(?<![A-Za-z0-9_])(lm__\d+|lw[jl]?__\d+)(?![A-Za-z0-9_])")
BINDING = re.compile(r"^( *)([A-Za-z_][A-Za-z0-9_]*) := (.*)$")
IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def group(s: str, i: int) -> int:
    """s[i] is `(`: the index after its `)`."""
    if i >= len(s) or s[i] != "(":
        raise Refused(f"expected `(` at {s[i: i + 40]!r}")
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    raise Refused("unbalanced parentheses")


def whole_group(s: str) -> str:
    """s is one parenthesized group: its inside."""
    if group(s, 0) != len(s):
        raise Refused(f"expected one parenthesized group: {s[:80]!r}")
    return s[1:-1]


def split_and(s: str) -> list[str]:
    """`A && B` at top level, exactly two operands."""
    a = group(s, 0)
    if not s.startswith(" && ", a):
        raise Refused(f"expected ` && ` after the first operand: {s[:80]!r}")
    return [s[:a], s[a + 4:]]


def token_re(name: str) -> re.Pattern:
    return re.compile(rf"(?<![A-Za-z0-9_]){name}(?![A-Za-z0-9_])")


def conjuncts(s: str) -> list[str]:
    """The atoms of a parenthesized conjunction tree."""
    if not s.startswith("(") or group(s, 0) != len(s):
        raise Refused(f"a range that is not a parenthesized conjunction: {s[:80]!r}")
    inner = s[1:-1]
    if inner.startswith("("):
        a = group(inner, 0)
        if inner.startswith(" && ", a):
            return conjuncts(inner[:a]) + conjuncts(inner[a + 4:])
    return [s]


def bounds(rng: str, binders: list[str]) -> dict[str, str]:
    """The lower bound of each binder; each binder has exactly one `(LO <= b)` and one `(b < HI)` and there is nothing else."""
    lows: dict[str, str] = {}
    highs: set[str] = set()
    for atom in conjuncts(rng):
        inner = atom[1:-1]
        found = False
        for b in binders:
            if inner.endswith(f" <= {b}"):
                lo = inner[: -len(f" <= {b}")]
                if b in lows:
                    raise Refused(f"two lower bounds of `{b}`")
                lows[b] = lo
                found = True
            elif inner.startswith(f"{b} < "):
                if b in highs:
                    raise Refused(f"two upper bounds of `{b}`")
                highs.add(b)
                found = True
        if not found:
            raise Refused(f"a conjunct of the range that bounds no binder: {atom[:80]!r}")
    if set(lows) != set(binders) or highs != set(binders):
        raise Refused("a binder without both bounds")
    return lows


def substitute(s: str, mapping: dict[str, str]) -> str:
    """Whole-token substitution; a replacement that stands as a whole argument drops its outer parentheses, as the printer
    writes an argument."""
    pattern = re.compile(r"(?<![A-Za-z0-9_])(" + "|".join(map(re.escape, mapping)) + r")(?![A-Za-z0-9_])")

    def one(m: re.Match) -> str:
        v = mapping[m.group(1)]
        before, after = s[: m.start()].rstrip(), s[m.end():].lstrip()
        if before.endswith(("(", ",")) and after.startswith((")", ",")) and v.startswith("(") and group(v, 0) == len(v):
            return v[1:-1]
        return v

    return pattern.sub(one, s)


def parse_inhale(text: str, n: str, inner_names: list[str]):
    """The inhale of statement <n> (without indent and tag): (receiver R, field f, binders, lower bounds)."""
    if not text.startswith("inhale "):
        raise Refused(f"a least statement without its `inhale`: {text[:80]!r}")
    s = text[len("inhale "):]
    g = group(s, 0)
    if not s[1: g - 1].endswith(" > 0"):
        raise Refused(f"the guard is not `(C > 0)`: {s[:g][:80]!r}")
    if not s.startswith(" ==> ", g):
        raise Refused("no ` ==> ` after the guard")
    body = whole_group(s[g + 5:])
    a, b = split_and(body)
    a_in = whole_group(a)
    m = re.match(r"^forall (k: Int(?:, j: Int(?:, l: Int)?)?) :: \{ (.*?) \} ", a_in)
    if not m:
        raise Refused(f"the bound is not `forall k: Int[, j: Int[, l: Int]] :: {{ T }} ...`: {a_in[:100]!r}")
    binders = [x.split(":")[0] for x in m.group(1).split(", ")]
    if inner_names != [f"lw{x}__{n}" for x in binders[1:]]:
        raise Refused(f"the witness `var` lines do not match the binders {binders}")
    trigger = m.group(2)
    tail = a_in[m.end():]
    r_end = group(tail, 0)
    rng = tail[:r_end]
    if not tail.startswith(" ==> ", r_end):
        raise Refused("no ` ==> ` after the range")
    claim = whole_group(tail[r_end + 5:])
    pre = f"lm__{n} <= perm("
    if not claim.startswith(pre) or group(claim, len(pre) - 1) != len(claim):
        raise Refused(f"the bound is not `lm__{n} <= perm(R.f)`: {claim[:80]!r}")
    x = claim[len(pre): -1]
    recv, dot, field = x.rpartition(".")
    if not dot or not re.match(r"^[vd]_\w+$", field):
        raise Refused(f"not a cell field: {x[:80]!r}")
    if trigger != recv:
        raise Refused("the trigger is not the receiver")
    lows = bounds(rng, binders)
    witness = {binders[0]: f"lw__{n}", **{x: f"lw{x}__{n}" for x in binders[1:]}}
    w_in = whole_group(b)
    w_a, w_b = split_and(w_in)
    if w_a != substitute(rng, witness):
        raise Refused("the witness's bounds are not the range's over the witness")
    claim2 = whole_group(w_b)
    expect = f"lm__{n} == perm({substitute(recv, witness)}.{field})"
    if claim2 != expect:
        raise Refused(f"the witness claim is not `{expect}`: {claim2[:120]!r}")
    return recv, field, binders, lows


def first_slot(recv: str, binders: list[str], lows: dict[str, str]) -> str:
    for b in binders[1:]:
        if lows[b] != "0":
            raise Refused(f"an inner binder `{b}` that does not start at 0")
    return substitute(recv, {binders[0]: lows["k"], **{b: "0" for b in binders[1:]}})


def inverse(lines: list[str]) -> tuple[list[str], list[int]]:
    out: list[str] = []
    origin: list[int] = []
    pending: list[tuple[str, str, str, list[str], dict[str, str]]] = []  # (n, recv, field, binders, lows)
    pending_indent = ""
    used: set[str] = set()  # the numbers of the method's statements
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("method ") or line == "}":
            if pending:
                raise Refused(f"a least statement with no binding before line {i + 1}")
            used = set()
        v = VAR_LM.match(line)
        if v:
            indent, _, n = v.groups()
            if pending and indent != pending_indent:
                raise Refused(f"a least statement at another indentation at line {i + 1}")
            if n in used:
                raise Refused(f"`lm__{n}` declared twice in one method (line {i + 1})")
            used.add(n)
            j = i + 1
            if j >= len(lines) or lines[j] != f"{indent}var lw__{n}: Int":
                raise Refused(f"line {j + 1}: expected `var lw__{n}: Int` right after `var lm__{n}: Perm`")
            j += 1
            inner: list[str] = []
            while j < len(lines):
                q = INNER.match(lines[j])
                if not q or q.group(1) != indent or q.group(4) != n:
                    break
                inner.append(q.group(2))
                j += 1
            if j >= len(lines) or not lines[j].startswith(indent + "inhale ") or not lines[j].endswith(" " + TAG):
                raise Refused(f"line {j + 1}: expected the tagged `inhale` of statement {n} (record {RECORD})")
            text = lines[j][len(indent): -len(TAG) - 1]
            recv, field, binders, lows = parse_inhale(text, n, inner)
            pending.append((n, recv, field, binders, lows))
            pending_indent = indent
            i = j + 1
            continue
        code = line.split("//")[0]
        if re.search(r"\b(inhale|assume)\b", code) or "cerastes:inhale-ok" in line:
            raise Refused(f"line {i + 1}: an `inhale` or `assume` that is not a least statement's: {line.strip()[:100]!r}")
        if pending:
            b = BINDING.match(line)
            if not b or b.group(1) != pending_indent:
                raise Refused(f"line {i + 1}: a least statement is not followed by a binding: {line.strip()[:100]!r}")
            indent, name, rhs = b.groups()
            copy = copy_form(rhs, pending)
            for n, recv, field, binders, lows in pending:
                lm = f"lm__{n}"
                if not token_re(lm).search(rhs):
                    raise Refused(f"line {i + 1}: the binding does not use `{lm}`")
                first = copy or first_slot(recv, binders, lows)
                rhs = token_re(lm).sub(lambda _: f"perm({first}.{field})", rhs)
            line = f"{indent}{name} := {rhs}"
            pending = []
        if NAMES.search(line):
            raise Refused(f"line {i + 1}: an `lm`/`lw` name outside its statement and binding: {line.strip()[:100]!r}")
        out.append(line)
        origin.append(i + 1)
        i += 1
    if pending:
        raise Refused("a least statement with no binding at the end of the file")
    return out, origin


def copy_form(rhs: str, pending) -> str | None:
    """A copy's `rd` binding is exactly the lesser of its two `lm`s over `[0, N)` of the source's block: its first slot is
    the bound source itself."""
    if len(pending) != 2:
        return None
    a, b = f"lm__{pending[0][0]}", f"lm__{pending[1][0]}"
    if rhs != f"({a} < {b}) ? {a} : {b}":
        return None
    sources = set()
    for _, recv, _, binders, lows in pending:
        m = re.match(r"^loc\(block_of\((\w+)\), k\)$", recv)
        if not m or binders != ["k"] or lows["k"] != "0" or not IDENT.match(m.group(1)):
            return None
        sources.add(m.group(1))
    return sources.pop() if len(sources) == 1 else None


if __name__ == "__main__":
    sys.exit(invcommon.main(inverse, __doc__))
