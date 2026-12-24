#!/usr/bin/env python3
"""T-U, S12's inverse transform: prove that a new tree of emitted Viper is the base tree with rows moved to landings.

usage: unland.py <base dir> <new dir> [--list FILE] [--changed-out FILE]

For every file of both trees: identical, or (a .vpr with its .map) the inverse of the landing move gives the base bytes.
The inverse removes the `goto l_end` before the first landing and every landing, and puts each landing's rows,
re-indented, followed by `goto l_end`, in place of its `goto l_ret__<k>`; a self-test file's `@ L<n>` header lines and
the map's line column are renumbered through the same line map.  Only the text of record 0038's amendment (items 7a and
9a) is accepted; anything else is refused.  A landing's map entries have one C position (the return's).  A statement of
a return's kinds that stands directly before the landing's jump and carries that position is listed (the cut may stand too
late there; the value's own rows can carry it), and is no failure.  A missing or extra file is refused.  `.regen.lock` is not read, and
MANIFEST's first line (the run's id) is not compared.

--list FILE         V-1 (paths below the directories): a listed file that did not change is a failure; a changed file
                    outside the list that the inverse proves is named, and is not one
--changed-out FILE  write the paths proved by inversion

Exit status: 0 everything proved, 1 something refused or a listed file unchanged, 2 usage."""
import argparse
import pathlib
import re
import sys

LABEL = re.compile(r"  label l_ret__([1-9]\d*)")
JUMP = re.compile(r"( +)goto l_ret__([1-9]\d*)")
# the statements a `return`'s rows are made of; a temporary is the only thing a row assigns
ROW = re.compile(r"(assert |exhale |fold )\S.*|if \(.*\) \{( \})?|\} else \{|\}|(t__\d+|out_\d+|exm_\w+) := \S.*")
EXPECT = re.compile(r"(// expect: error (\S+) @ L)([1-9]\d*)")


class Refused(Exception):
    pass


def indent(line):
    return len(line) - len(line.lstrip(" "))


def method_bodies(lines):
    """(header line, index after `{`, index of `}`) of every method with a body."""
    i = 0
    while i < len(lines):
        if lines[i].startswith("method "):
            j = i + 1
            while j < len(lines) and lines[j].startswith("  "):
                j += 1
            if j < len(lines) and lines[j] == "{":
                if "}" not in lines[j:]:
                    raise Refused("method at line %d has no closing brace" % (i + 1))
                end = lines.index("}", j)
                yield lines[i], j + 1, end
                i = end
        i += 1


def lines_in_while(lines, first, end):
    """The indices of the body lines that stand inside a `while`'s block."""
    inside = set()
    blocks = []  # (indent of the opener, whether it is a while's)
    header = None  # indent of a `while (` whose `{` has not come
    for a in range(first, end):
        s, g = lines[a].strip(), indent(lines[a])
        if any(w for _, w in blocks):
            inside.add(a)
        if header is not None and s == "{" and g == header:
            blocks.append((g, True))
            header = None
        elif s.startswith("while ("):
            header = g
        elif s == "} else {" or s == "}":
            if not blocks or blocks[-1][0] != g:
                raise Refused("unbalanced block at line %d" % (a + 1))
            _, w = blocks.pop()
            if s != "}":
                blocks.append((g, w))
        elif s.endswith("{"):
            blocks.append((g, False))
    if blocks or header is not None:
        raise Refused("unbalanced blocks in the method that ends at line %d" % (end + 1))
    return inside


def check_rows(lines, rows, methods):
    """A landing's lines: rows at the method's level, in balanced `if` blocks, none of them a call."""
    depth = 0
    for a in rows:
        s = lines[a].strip()
        called = re.match(r"\w+ := (\w+)\(", s)
        if not ROW.fullmatch(s) or (called and called.group(1) in methods):
            raise Refused("line %d is not a statement of a return's rows: %r" % (a + 1, lines[a]))
        if s.startswith("}"):
            depth -= 1
        if depth < 0 or indent(lines[a]) != 2 + 2 * depth:
            raise Refused("line %d is not at its block's indent" % (a + 1))
        if s.endswith("{"):
            depth += 1
    if depth != 0:
        raise Refused("an `if` of a landing is not closed before line %d" % (rows.stop + 1))


def landings(lines, header, first, end, methods):
    """None for a method without landings, else (index of the `goto l_end` before them, index of `label l_end`,
    {jump index: rows range})."""
    labels, jumps = [], []
    inside = lines_in_while(lines, first, end)
    for a in range(first, end):
        if lines[a].strip() == "goto l_end" and a in inside:
            raise Refused("`goto l_end` inside a while at line %d" % (a + 1))
        if "l_ret" not in lines[a]:
            continue
        if m := LABEL.fullmatch(lines[a]):
            labels.append((a, int(m.group(1))))
        elif m := JUMP.fullmatch(lines[a]):
            jumps.append((a, int(m.group(2))))
        else:
            raise Refused("line %d names a landing in an unknown shape: %r" % (a + 1, lines[a]))
    if not labels and not jumps:
        return None
    numbers = list(range(1, len(labels) + 1))
    if not labels or [k for _, k in labels] != numbers:
        raise Refused("the landings' labels are %s, not 1 to n in order" % [k for _, k in labels])
    if [k for _, k in jumps] != numbers:
        raise Refused("the jumps are %s for labels %s: each label takes one jump, in order" % ([k for _, k in jumps], numbers))
    ends = [a for a in range(first, end) if lines[a] == "  label l_end"]
    if len(ends) != 1 or ends[0] < labels[-1][0]:
        raise Refused("the method with landings must have one `label l_end`, after them")
    before = labels[0][0] - 1
    if lines[before] != "  goto l_end" or before in inside:
        raise Refused("no `goto l_end` before the first landing (line %d)" % (labels[0][0] + 1))
    m = re.search(r" returns \((.*)\)$", header)
    results = [p.split(":")[0].strip() for p in m.group(1).split(",")] if m else []
    moved = {}
    stops = [a for a, _ in labels[1:]] + [ends[0]]
    for (label, _), stop, (jump, k) in zip(labels, stops, jumps):
        if jump >= before or jump not in inside:
            raise Refused("`goto l_ret__%d` at line %d is not inside a while" % (k, jump + 1))
        if lines[stop - 1] != "  goto l_end":
            raise Refused("landing %d does not end in `goto l_end`" % k)
        rows = range(label + 1, stop - 1)
        check_rows(lines, rows, methods)
        if results:
            prev = lines[jump - 1]
            if indent(prev) != indent(lines[jump]) or " := " not in prev or prev.strip().split(" := ")[0] not in results:
                raise Refused("the line before `goto l_ret__%d` is not the result's assignment: %r" % (k, prev))
        moved[jump] = rows
    return before, ends[0], moved


def check_landings(lines, map_text, moves):
    """Each landing's map entries have one C position (file, line, column): the return's.  Returns the statements of a
    return's kinds that carry that position directly before the landing's jump (a cut that may stand too late: the value's
    own rows can carry it, so they are listed, not refused)."""
    at = {}
    for e in map_text.split("\n")[:-1]:
        f = e.split("\t")
        at.setdefault(int(f[0]) - 1, set()).add(tuple(f[3:6]))
    late = []
    for jump, rows in moves:
        theirs = set().union(*(at.get(r, set()) for r in rows))
        if len(theirs) > 1:
            raise Refused("the landing of the jump at line %d has rows of %d C positions: %s" % (jump + 1, len(theirs), sorted(theirs)))
        g, a = indent(lines[jump]), jump - 1
        while indent(lines[a]) == g and ROW.fullmatch(lines[a].strip()):
            start = a
            if lines[a].strip() == "}":
                start -= 1
                while indent(lines[start]) > g or lines[start].strip() == "} else {":
                    start -= 1
            if not any(at.get(x, set()) & theirs for x in range(start, a + 1)):
                break
            late.append(start)
            a = start - 1
    return late


def invert(text):
    """(base text, {new line number: base line number}, [(jump, rows)] by line index) of a .vpr with landings."""
    lines = text.split("\n")
    out, place, moves = [], {}, []
    done = 0
    found = False

    def keep(a):
        out.append(lines[a])
        place[a + 1] = len(out)

    methods = {m.group(1) for line in lines if (m := re.match(r"method (\w+)\(", line))}
    for header, first, end in method_bodies(lines):
        got = landings(lines, header, first, end, methods)
        if got is None:
            continue
        found = True
        before, label_end, moved = got
        moves += sorted(moved.items())
        for a in range(done, before):
            if a not in moved:
                keep(a)
                continue
            g = indent(lines[a])
            for r in moved[a]:
                out.append(" " * g + lines[r][2:])
                place[r + 1] = len(out)
            out.append(" " * g + "goto l_end")
        done = label_end
    if not found:
        raise Refused("differs from the base and has no landing")
    for a in range(done, len(lines)):
        keep(a)
    renumber_header(lines, out, place)
    return "\n".join(out), place, moves


def renumber_header(lines, out, place):
    """A self-test file's `// expect: error <cat> @ L<n>` lines, which the generator sorts by (line, category)."""
    found = []
    for n, line in enumerate(lines):
        if not line.startswith("//") or line.startswith("// cerastes:"):
            break
        if m := EXPECT.fullmatch(line):
            found.append((n, int(m.group(3)), m.group(2), m.group(1)))
    keys = [(at, cat) for _, at, cat, _ in found]
    if keys != sorted(keys):
        raise Refused("the header's expect lines are not in the generator's order")
    moved = []
    for _, at, cat, prefix in found:
        if at not in place:
            raise Refused("the header expects an error at line %d, which the base has no line for" % at)
        moved.append((place[at], cat, prefix))
    for (n, _, _, _), (at, _, prefix) in zip(found, sorted(moved)):
        out[place[n + 1] - 1] = "%s%d" % (prefix, at)


def invert_map(text, place):
    if text and not text.endswith("\n"):
        raise Refused("the map does not end in a newline")
    entries = []
    last = 0
    for line in text.split("\n")[:-1]:
        head, tab, rest = line.partition("\t")
        if not tab or not head.isdigit():
            raise Refused("a map line without a line number: %r" % line)
        at = int(head)
        if at < last:
            raise Refused("the new map is not in line order at line %d of the Viper" % at)
        last = at
        if at not in place:
            raise Refused("a map entry on line %d, which the base has no line for" % at)
        entries.append((place[at], rest))
    entries.sort(key=lambda e: e[0])
    return "".join("%d\t%s\n" % e for e in entries)


def first_difference(want, got):
    a, b = want.split("\n"), got.split("\n")
    for n, (x, y) in enumerate(zip(a, b), 1):
        if x != y:
            return "line %d: base %r, inverse %r" % (n, x, y)
    return "base %d lines, inverse %d" % (len(a), len(b))


def files(root):
    return {p.relative_to(root).as_posix() for p in root.rglob("*") if p.is_file() and p.name != ".regen.lock"}


def main():
    parser = argparse.ArgumentParser(usage=__doc__.split("usage: ")[1].split("\n")[0])
    parser.add_argument("base", type=pathlib.Path)
    parser.add_argument("new", type=pathlib.Path)
    parser.add_argument("--list", type=pathlib.Path)
    parser.add_argument("--changed-out", type=pathlib.Path)
    args = parser.parse_args()
    for d in (args.base, args.new):
        if not d.is_dir():
            parser.error("%s is not a directory" % d)
    base_files, new_files = files(args.base), files(args.new)
    if not base_files:
        parser.error("%s holds no file" % args.base)
    refused = ["%s: missing from the new tree" % r for r in sorted(base_files - new_files)]
    refused += ["%s: not in the base tree" % r for r in sorted(new_files - base_files)]
    both = base_files & new_files
    identical, proved, late = 0, [], []
    for rel in sorted(both):
        a, b = (args.base / rel).read_bytes(), (args.new / rel).read_bytes()
        if rel == "MANIFEST":
            a, b = a.split(b"\n", 1)[-1], b.split(b"\n", 1)[-1]
        if a == b:
            identical += 1
            continue
        if rel.endswith(".vpr.map") and rel[:-4] in both:
            continue  # judged with its .vpr
        if not rel.endswith(".vpr") or rel + ".map" not in both:
            refused.append("%s: differs, and is not a .vpr with a .map" % rel)
            continue
        try:
            text, place, moves = invert(b.decode())
            if text.encode() != a:
                raise Refused("the inverse is not the base text (%s)" % first_difference(a.decode(), text))
            new_map = (args.new / (rel + ".map")).read_bytes().decode()
            got = invert_map(new_map, place)
            lines = b.decode().split("\n")
            late += ["%s: line %d: %s" % (rel, n + 1, lines[n].strip()) for n in check_landings(lines, new_map, moves)]
            want = (args.base / (rel + ".map")).read_bytes().decode()
            if got != want:
                raise Refused("the inverse of the map is not the base map (%s)" % first_difference(want, got))
        except Refused as e:
            refused.append("%s: %s" % (rel, e))
            continue
        proved.append(rel)
    for rel in sorted(both):
        if rel.endswith(".vpr.map") and rel[:-4] in both and (args.base / rel[:-4]).read_bytes() == (args.new / rel[:-4]).read_bytes() \
                and (args.base / rel).read_bytes() != (args.new / rel).read_bytes():
            refused.append("%s: differs, and its .vpr is identical" % rel)
    for line in refused:
        print("REFUSED", line)
    for line in late:
        print("LISTED, AT THE RETURN'S POSITION BEFORE ITS JUMP", line)
    unmoved = []
    if args.list:
        listed = set(args.list.read_text().split())
        unmoved = sorted(listed - set(proved))
        for rel in unmoved:
            print("LISTED, NOT PROVED AS MOVED", rel)
        for rel in sorted(set(proved) - listed):
            print("outside the list, proved:", rel)
    if args.changed_out:
        args.changed_out.write_text("".join(r + "\n" for r in proved))
    print("unland.py: base %d files, new %d; identical %d; .vpr proved by inversion (each with its .map) %d; refused %d; "
          "statements listed before a jump %d%s"
          % (len(base_files), len(new_files), identical, len(proved), len(refused), len(late),
             "; listed and not proved %d" % len(unmoved) if args.list else ""))
    sys.exit(1 if refused or unmoved else 0)


if __name__ == "__main__":
    main()
