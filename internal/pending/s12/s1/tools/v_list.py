#!/usr/bin/env python3
"""V-1's list by rule (S12 plan section 1): every .vpr with a `goto l_end` inside a Viper `while`.

usage: v_list.py <base vpr dir> <base self-test dir> <v-list.txt> <v-selftest.txt>

A list line is the file's path below its directory.  The block reader accepts only the shapes the emitter writes (a `while (`
header, its `invariant` and `decreases` lines one level deeper, a `{` at the header's indent) and fails on anything else."""
import collections
import pathlib
import sys


def methods(lines):
    """(name, first body line index, closing `}` index) of every method with a body."""
    i = 0
    while i < len(lines):
        if not lines[i].startswith("method "):
            i += 1
            continue
        name = lines[i][7:].split("(")[0]
        j = i + 1
        while j < len(lines) and lines[j].startswith("  "):
            j += 1
        if j < len(lines) and lines[j] == "{":
            end = lines.index("}", j)
            yield name, j + 1, end
            i = end + 1
        else:
            i = j


def loop_returns(lines, first, end):
    """(line index, while depth) of every `goto l_end` of the body lines[first:end] that is inside at least one while."""
    stack = []
    pending = None
    found = []
    for a in range(first, end):
        s = lines[a].strip()
        ind = len(lines[a]) - len(lines[a].lstrip(" "))
        if pending is not None:
            if s == "{" and ind == pending:
                stack.append("while")
                pending = None
            elif not (ind == pending + 2 and (s.startswith("invariant ") or s.startswith("decreases"))):
                raise ValueError("line %d: not a while header's line: %r" % (a + 1, lines[a]))
            continue
        if s.startswith("while ("):
            pending = ind
        elif s == "{":
            stack.append("block")
        elif s == "} else {":
            stack.pop()
            stack.append("if")
        elif s.startswith("if (") and s.endswith("{"):
            stack.append("if")
        elif s == "}":
            stack.pop()
        elif s.endswith("{"):
            raise ValueError("line %d: an opener this reader does not know: %r" % (a + 1, lines[a]))
        elif s == "goto l_end" and "while" in stack:
            found.append((a, stack.count("while")))
    if stack or pending is not None:
        raise ValueError("unbalanced blocks before line %d" % (end + 1))
    return found


def scan(root):
    out, depths, per_method = [], collections.Counter(), collections.Counter()
    files = sorted(p.relative_to(root).as_posix() for p in root.rglob("*.vpr"))
    for rel in files:
        lines = (root / rel).read_text().split("\n")
        hits = []
        try:
            for name, first, end in methods(lines):
                d = loop_returns(lines, first, end)
                if d:
                    per_method[len(d)] += 1
                    hits += [depth for _, depth in d]
        except ValueError as e:
            raise SystemExit("v_list.py: %s: %s" % (rel, e))
        if hits:
            out.append(rel)
            depths.update(hits)
    return files, out, depths, per_method


def main():
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    for root, listing in ((sys.argv[1], sys.argv[3]), (sys.argv[2], sys.argv[4])):
        files, out, depths, per_method = scan(pathlib.Path(root))
        pathlib.Path(listing).write_text("".join(r + "\n" for r in out))
        print("%s: %d .vpr, %d with a return inside a loop; returns by loop depth %s; methods by number of such returns %s"
              % (root, len(files), len(out), dict(sorted(depths.items())), dict(sorted(per_method.items()))))


if __name__ == "__main__":
    main()
