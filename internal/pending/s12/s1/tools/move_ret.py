#!/usr/bin/env python3
"""The forward move of S12 (record 0038, amended by S12, item 7a) made by script from base text: for the lint-owner and the
il-analyst before the lowering writes it, and to try unland.py.  It is not evidence of what the lowering does.

usage: move_ret.py <base dir> <out dir> <list file>     (list: paths below <base dir>, as v_list.py writes them)

Each listed file and its .map are written below <out dir>: for every `goto l_end` inside a `while`, the rows after the
value move, re-indented to the method's level, under `label l_ret__<k>` (k from 1 in each method), and the jump becomes
`goto l_ret__<k>`; before `label l_end` come one `goto l_end` and the landings, each ending in `goto l_end`.  A self-test
file's `@ L<n>` header lines and every map's line column follow the lines.

Where the rows begin: after the last `res... :=` of the jump's block for a function with a result; else the longest run of
row statements (assert, exhale, fold, an `if` block of those, an assignment of a temporary) before the jump whose mapped
lines are all at the C position of the nearest mapped one."""
import pathlib
import re
import sys

import v_list

TEMP = re.compile(r"(t__\d+|out_\d+|exm_\w+) := ")


def indent(line):
    return len(line) - len(line.lstrip(" "))


def results(lines, first):
    """The names in the `returns (...)` of the method whose body begins at lines[first]."""
    i = first - 1
    while not lines[i].startswith("method "):
        i -= 1
    m = re.search(r" returns \((.*)\)$", lines[i])
    return [p.split(":")[0].strip() for p in m.group(1).split(",")] if m and m.group(1) else []


def rows_start(lines, jump, res, c_line):
    """The index of the first row of the return whose `goto l_end` is lines[jump]; c_line: {line index: C position}."""
    g = indent(lines[jump])
    if res:
        a = jump - 1
        while indent(lines[a]) >= g:
            if indent(lines[a]) == g and lines[a].strip().split(" := ")[0] in res and " := " in lines[a]:
                return a + 1
            a -= 1
        raise ValueError("no result assignment before the jump at line %d" % (jump + 1))
    here = next((c_line[a] for a in range(jump - 1, -1, -1) if a in c_line), None)
    start = jump
    while start > 0 and indent(lines[start - 1]) >= g:
        a = start - 1
        s = lines[a].strip()
        if indent(lines[a]) != g:
            break
        if s == "}":
            a -= 1
            while indent(lines[a]) > g or lines[a].strip() == "} else {":
                a -= 1
            if not lines[a].strip().startswith("if ("):
                break
        elif not (s.startswith(("assert ", "exhale ", "fold ")) or TEMP.match(s) or (s.startswith("if (") and s.endswith("{ }"))):
            break
        if any(c_line.get(x, here) != here for x in range(a, start)):
            break
        start = a
    return start


def move(text, map_text):
    """(new text, new map text) of one file."""
    lines = text.split("\n")
    entries = [e.split("\t") for e in map_text.split("\n") if e]
    c_line = {}
    for e in entries:
        c_line.setdefault(int(e[0]) - 1, (e[3], e[4], e[5]))
    out, origin = [], []
    done = 0

    def keep(a, text_=None):
        out.append(lines[a] if text_ is None else text_)
        origin.append(a)

    def new(text_):
        out.append(text_)
        origin.append(None)

    for _, first, end in v_list.methods(lines):
        res = results(lines, first)
        moves = {jump: rows_start(lines, jump, res, c_line) for jump, _ in v_list.loop_returns(lines, first, end)}
        if not moves:
            continue
        for a in range(done, first):
            keep(a)
        landings, skip = [], {}
        for k, (jump, start) in enumerate(sorted(moves.items()), 1):
            g = indent(lines[jump])
            landings.append((k, range(start, jump), g))
            for a in range(start, jump):
                skip[a] = True
            skip[jump] = " " * g + "goto l_ret__%d" % k
        for a in range(first, end):
            if lines[a] == "  label l_end":
                new("  goto l_end")
                for k, rows, g in landings:
                    new("  label l_ret__%d" % k)
                    for r in rows:
                        keep(r, "  " + lines[r][g:])
                    new("  goto l_end")
            if a not in skip:
                keep(a)
            elif skip[a] is not True:
                keep(a, skip[a])
        done = end
    for a in range(done, len(lines)):
        keep(a)

    place = {a: n for n, a in enumerate(origin) if a is not None}
    head = 0
    while head < len(out) and out[head].startswith("//") and not out[head].startswith("// cerastes:"):
        head += 1
    expects = []
    for n in range(head):
        m = re.fullmatch(r"(// expect: error (\S+) @ L)(\d+)", out[n])
        if m:
            expects.append((n, place[int(m.group(3)) - 1] + 1, m.group(2), m.group(1)))
    for (n, _, _, _), (_, at, _, prefix) in zip(expects, sorted(expects, key=lambda x: (x[1], x[2]))):
        out[n] = "%s%d" % (prefix, at)
    for e in entries:
        e[0] = str(place[int(e[0]) - 1] + 1)
    entries.sort(key=lambda e: int(e[0]))
    return "\n".join(out), "".join("\t".join(e) + "\n" for e in entries)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    base, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
    names = pathlib.Path(sys.argv[3]).read_text().split()
    for rel in names:
        text, map_text = move((base / rel).read_text(), (base / (rel + ".map")).read_text())
        target = out / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        for path, t in ((target, text), (out / (rel + ".map"), map_text)):
            path.unlink(missing_ok=True)
            path.write_text(t)
    print("%d files and their maps written below %s" % (len(names), out))


if __name__ == "__main__":
    main()
