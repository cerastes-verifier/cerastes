#!/usr/bin/env python3
"""unorderd.py NEW_TREE BASE_TREE [--list FILE] | unorderd.py IN.vpr OUT.vpr

The inverse of order D (record 0081 item 4, plan section 3 T-U): an owned atom's marked rows that stand before its shape
row (value then flag per leaf, bare or inside `if (g) { }`) go back behind the amount rows, each leaf's pair before that
leaf's flag row (or, for a marked parameter's atom, its type-range row) in the same call, and where a leaf has neither
(a marked parameter's atom of a type with no range), before the next leaf's pair or where the atom's rows end; the map's order and, in a
self-test file, the header's `@ L<n>` are restored.  It moves lines only (the guarded pairs are one `if (g) { }` per leaf,
as the base writes them) and refuses a run before a shape row that is not whole value/flag pairs over one range, or a pair
it cannot place."""

from __future__ import annotations

import re
import sys

import invcommon
from invcommon import Refused
from unleast import bounds, group

BINDERS = r"k: Int(?:, j: Int(?:, l: Int)?)?"
MARKED = re.compile(rf"^( *)assert (forall ({BINDERS}) :: \{{ (.*?) \}} (\(.*) ==> acc\((.*)\))$")
IF = re.compile(r"^( *)if \((.*)\) \{$")


def parse_marked(line: str):
    """(indent, binders, R, RANGE, field, B) of an owned marked row (an `acc` with no amount over a range of a block), or
    None."""
    m = MARKED.match(line)
    if not m:
        return None
    indent, _, binders_text, trigger, rng, acc = m.groups()
    recv, dot, field = acc.rpartition(".")
    if not dot or not re.match(r"^[vd]_\w+$", field) or trigger != recv:
        return None
    binders = [x.split(":")[0] for x in binders_text.split(", ")]
    try:
        end = group(rng, 0)
        if end != len(rng):
            return None
        lo = bounds(rng, binders)["k"]
    except Refused:
        return None
    b = re.match(r"^\(*offset_of\((\w+)\)", lo)
    if not b:
        return None
    return indent, binders, recv, rng, field, b.group(1)


def marked_block(lines: list[str], i: int):
    """A marked row, or `if (g) {` marked rows `}`, starting at line i: (end, guard or None, rows) or None."""
    m = IF.match(lines[i])
    if m:
        indent, guard = m.groups()
        rows = []
        j = i + 1
        while j < len(lines):
            r = parse_marked(lines[j])
            if not r or r[0] != indent + "  ":
                break
            rows.append((j, r))
            j += 1
        if rows and j < len(lines) and lines[j] == indent + "}":
            return j + 1, (indent, guard), rows
        return None
    r = parse_marked(lines[i])
    if r:
        return i + 1, None, [(i, r)]
    return None


def is_shape(line: str, indent: str, block: str, guard: str | None) -> bool:
    if not line.startswith(indent + "assert ") or line.startswith(indent + "assert forall "):
        return False
    text = line[len(indent) + len("assert "):]
    if guard is not None:
        if not text.startswith(f"({guard}) ==> ("):
            return False
    return f"len(block_of({block}))" in text and f"{block} != null" in text


def in_a_call(lines: list[str], shape: int, indent: str) -> bool:
    """Whether the shape row at `shape` is a call's: the amount rows of the call follow before the path leaves the call's rows.
    (A return writes marked rows before its shape row too, in the base: it has no amount rows.)"""
    for s in lines[shape + 1:]:
        if re.match(rf"^{indent}assert t__\d+ < write$", s):
            return True
        if (not s.startswith(indent) or s == "}" or re.match(rf"^{indent}(?:label|goto|exhale) ", s)
                or re.match(rf"^{indent}(?:[\w, ]+ := )?(?:f_|fnptr_call_)\w+\(", s)):
            return False
    return False


CALL_OR_LABEL = r"(?:(?:label|goto|exhale) |(?:[\w, ]+ := )?(?:f_|fnptr_call_)\w+\()"
SHAPE_BLOCK = re.compile(r"len\(block_of\((\w+)\)\)")


def blocks_up_to(lines: list[str], shape: int, indent: str) -> set[str]:
    """The blocks of this call's atoms up to the one whose shape row is at `shape`."""
    found = set(SHAPE_BLOCK.findall(lines[shape]))
    for j in range(shape - 1, -1, -1):
        s = lines[j]
        if not s.startswith(indent) or s == "{" or re.match(rf"^{indent}{CALL_OR_LABEL}", s):
            break
        if s.startswith(indent + "assert ") and not s.startswith(indent + "assert forall "):
            found.update(SHAPE_BLOCK.findall(s))
    return found


def end_of_rows(lines: list[str], start: int, indent: str, blocks: set[str]) -> int:
    """Where the rows of the atoms of `blocks` after the amounts end: the first line past the amount rows that is no row
    over one of those blocks."""
    j = start
    while j < len(lines) and not re.match(rf"^{indent}assert .* < write$", lines[j]):
        j += 1
    while j < len(lines) and re.match(rf"^{indent}(?:assert .* < write|assert none < .*|\w+ := .*)$", lines[j]):
        j += 1
    while j < len(lines):
        s = lines[j]
        if re.match(rf"^{indent}if \(", s):
            k = j + 1
            while k < len(lines) and lines[k].startswith(indent + "  "):
                k += 1
            if k < len(lines) and lines[k] == indent + "}":
                used = set(re.findall(r"offset_of\((\w+)\) (?:\+ [^<]*)?<= k\b", "\n".join(lines[j: k])))
                if used and used <= blocks:
                    j = k + 1
                    continue
            return j
        m = re.match(rf"^{indent}assert (?:\(.*?\) ==> \()?forall .*?offset_of\((\w+)\)", s)
        if m and m[1] in blocks:
            j += 1
            continue
        return j
    raise Refused(f"no end of the rows of a call (from line {start + 1})")


def trailing_row(lines: list[str], start: int, indent: str, binders: list[str], recv: str, rng: str, suffix: str,
                 guard: str | None) -> int | None:
    """The first flag row or type-range row of this leaf and range after the call's amount rows, or None."""
    head = ", ".join(f"{b}: Int" for b in binders)
    quant = f"forall {head} :: {{ {recv} }} {rng} ==> "
    flag = quant + f"{recv}.d_{suffix}"
    rng_row = quant + f"({recv}.d_{suffix} ==> "
    amounts = False
    for j in range(start, len(lines)):
        s = lines[j]
        if re.match(rf"^{indent}assert t__\d+ < write$", s):
            amounts = True
            continue
        if s == "}" or re.match(rf"^{indent}(?:[\w, ]+ := )?(?:f_|fnptr_call_)\w+\(", s):
            break
        if not amounts or not s.startswith(indent + "assert "):
            continue
        body = s[len(indent) + len("assert "):]
        if guard is not None:
            if not body.startswith(f"({guard}) ==> ("):
                continue
            body = body[len(f"({guard}) ==> ("): -1]
        if body == flag or body.startswith(rng_row):
            return j
    return None


def inverse(lines: list[str]) -> tuple[list[str], list[int]]:
    # moved[j] = lines to insert before input line j; removed = input lines taken out of their place
    moved: dict[int, list[tuple[str, int]]] = {}
    removed: set[int] = set()
    i = 0
    while i < len(lines):
        first = marked_block(lines, i)
        if not first:
            i += 1
            continue
        run = []
        j = i
        while j < len(lines):
            b = marked_block(lines, j)
            if not b:
                break
            run.append((j, b))
            j = b[0]
        blocks = {r[1][5] for _, b in run for r in b[2]}
        guards = {b[1][1] if b[1] else None for _, b in run}
        indents = {b[1][0] if b[1] else b[2][0][1][0] for _, b in run}
        shaped = (len(blocks) == 1 and len(guards) == 1 and len(indents) == 1 and j < len(lines)
                  and is_shape(lines[j], next(iter(indents)), next(iter(blocks)), next(iter(guards)))
                  and in_a_call(lines, j, next(iter(indents))))
        if not shaped:
            i = j
            continue
        indent, guard = next(iter(indents)), next(iter(guards))
        rows = [r for _, b in run for r in b[2]]
        if len(rows) % 2:
            raise Refused(f"an odd number of marked rows before the shape row at line {j + 1}")
        pairs = []
        for k in range(0, len(rows), 2):
            (iv, v), (idn, d) = rows[k], rows[k + 1]
            if not (v[4].startswith("v_") and d[4] == "d_" + v[4][2:] and v[1:4] == d[1:4]):
                raise Refused(f"marked rows at line {iv + 1} that are not a value/flag pair of one leaf and range")
            pairs.append((iv, idn, v))
        for _, b in run:
            start = _
            removed.update(range(start, b[0]))
        # the last leaf first: a leaf with no row of its own after it (a marked parameter's atom of a type with no range) goes
        # before the next leaf's pair, the last one where the atom's rows end
        places: list[int] = []
        next_place = None
        for iv, idn, v in reversed(pairs):
            _, binders, recv, rng, field, _b = v
            at = trailing_row(lines, j, indent, binders, recv, rng, field[2:], guard)
            if at is None:
                at = next_place if next_place is not None else end_of_rows(lines, j, indent, blocks_up_to(lines, j, indent))
            next_place = at
            places.append(at)
        places.reverse()
        for (iv, idn, v), at in zip(pairs, places):
            out = moved.setdefault(at, [])
            if guard is None:
                out += [(lines[iv], iv + 1), (lines[idn], idn + 1)]
            else:
                # one `if (g) { }` per leaf, as the base writes it
                top = next((s for s, b in run if b[1] and any(n == iv for n, _r in b[2])), None)
                close = next((b[0] - 1 for s, b in run if s == top), None)
                alone = sum(len(b[2]) for s, b in run if s == top) == 2
                out += [(f"{indent}if ({guard}) {{", top + 1 if alone else 0), (lines[iv], iv + 1), (lines[idn], idn + 1),
                        (f"{indent}}}", close + 1 if alone else 0)]
        i = j
    result: list[str] = []
    origin: list[int] = []
    for n, line in enumerate(lines):
        for text, o in moved.get(n, []):
            result.append(text)
            origin.append(o)
        if n not in removed:
            result.append(line)
            origin.append(n + 1)
    return result, origin


if __name__ == "__main__":
    sys.exit(invcommon.main(inverse, __doc__))
