#!/usr/bin/env python3
"""uncopy.py NEW_TREE BASE_TREE [--list FILE] | uncopy.py IN.vpr OUT.vpr

The inverse of record 0081 item 5 alone, for a base that already holds item 1's call statements: removes only the groups in
the copy form (two least statements over `loc(block_of(st), k)` of one bound source `st`, whose binding is exactly the
lesser of the two), puts `perm(st.f)` back, keeps every other least statement, renumbers each method's `lm`/`lw` names in
the order of their declarations (both numberings run per method), and restores the map's lines.  It refuses what unleast.py
refuses, and a removed group in a method that calls no contract that keeps a share (T-K, keepers.py).  unleast.py's parser."""

from __future__ import annotations

import re
import sys

import invcommon
import keepers
import unleast
from invcommon import Refused

METHOD = re.compile(r"^method (\w+)\(")
NUMBERED = re.compile(r"(?<![A-Za-z0-9_])(lm|lw|lwj|lwl)__(\d+)(?![A-Za-z0-9_])")
COUNT = {"groups": 0, "methods": set()}


def keeping_methods(lines: list[str]) -> set[str]:
    """The methods of the file whose body calls an `f_*`/`fnptr_call_*` contract of the file that keeps a share."""
    methods: list[keepers.Method] = []
    m = None
    in_body = False
    for line in lines:
        h = keepers.HEADER.match(line)
        if h:
            m = keepers.Method(h.group(1))
            methods.append(m)
            in_body = False
            continue
        if m is None:
            continue
        if not in_body:
            if line.startswith("  requires "):
                m.requires.append(line[len("  requires "):])
            elif line.startswith("  ensures "):
                m.ensures.append(line[len("  ensures "):])
            elif line == "{":
                in_body = True
        elif line == "}":
            m = None
        else:
            m.body.append(line)
    keep = {c.name for c in methods if c.name.startswith(("f_", "fnptr_call_")) and not c.name.endswith("__wf")
            and keepers.unpartnered(c, *keepers.VARIANTS["full"])}
    out = set()
    for x in methods:
        for line in x.body:
            c = keepers.CALL.match(line)
            if c and c.group(1) in keep:
                out.add(x.name)
    return out


def inverse(lines: list[str]) -> tuple[list[str], list[int]]:
    keeping = keeping_methods(lines)
    out: list[str] = []
    origin: list[int] = []
    method = ""
    i = 0
    while i < len(lines):
        m = METHOD.match(lines[i])
        if m:
            method = m.group(1)
        if not unleast.VAR_LM.match(lines[i]):
            out.append(lines[i])
            origin.append(i + 1)
            i += 1
            continue
        start = i
        pending = []
        indent = unleast.VAR_LM.match(lines[i]).group(1)
        while i < len(lines) and (v := unleast.VAR_LM.match(lines[i])) and v.group(1) == indent:
            n = v.group(3)
            j = i + 1
            if j >= len(lines) or lines[j] != f"{indent}var lw__{n}: Int":
                raise Refused(f"line {j + 1}: expected `var lw__{n}: Int`")
            j += 1
            inner = []
            while j < len(lines) and (q := unleast.INNER.match(lines[j])) and q.group(4) == n:
                inner.append(q.group(2))
                j += 1
            if j >= len(lines) or not lines[j].startswith(indent + "inhale ") or not lines[j].endswith(" " + unleast.TAG):
                raise Refused(f"line {j + 1}: expected the tagged `inhale` of statement {n}")
            recv, field, binders, lows = unleast.parse_inhale(lines[j][len(indent): -len(unleast.TAG) - 1], n, inner)
            pending.append((n, recv, field, binders, lows))
            i = j + 1
        b = unleast.BINDING.match(lines[i]) if i < len(lines) else None
        if not b or b.group(1) != indent:
            raise Refused(f"line {i + 1}: a least statement is not followed by a binding")
        _, name, rhs = b.groups()
        source = unleast.copy_form(rhs, pending)
        if source is None:
            out.extend(lines[start: i + 1])
            origin.extend(range(start + 1, i + 2))
        else:
            if method not in keeping:
                raise Refused(f"a copy's statements in `{method}`, which calls no keeping contract (line {start + 1})")
            for n, _, field, _, _ in pending:
                rhs = unleast.token_re(f"lm__{n}").sub(lambda _m: f"perm({source}.{field})", rhs)
            out.append(f"{indent}{name} := {rhs}")
            origin.append(i + 1)
            COUNT["groups"] += 1
            COUNT["methods"].add(method)
        i += 1
    # renumber per method, in the order of the `var lm__<n>` lines
    new: list[str] = []
    numbers: dict[str, str] = {}
    for line in out:
        if METHOD.match(line):
            numbers = {}
        v = unleast.VAR_LM.match(line)
        if v:
            numbers[v.group(3)] = str(len(numbers))
        new.append(NUMBERED.sub(lambda m: f"{m.group(1)}__{numbers.get(m.group(2), m.group(2))}", line))
    return new, origin


if __name__ == "__main__":
    rc = invcommon.main(inverse, __doc__)
    print(f"copy groups removed: {COUNT['groups']}")
    sys.exit(rc)
