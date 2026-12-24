#!/usr/bin/env python3
"""unnest.py [--item18 | --both] <base vpr dir> <new vpr dir>: record 0073 items 17 and 18's proofs (S13, plan §3 "Proofs"), the inverses of the nested fold on demand and of the chain `unfold`s.

For every .vpr and .vpr.map that both trees hold and that differ: every FOLD ON DEMAND (`if (perm(Q(A)) < write) { ... fold acc(Q(A), write) }`) of the new file has its
nested blocks removed (recognized by their exact head and place: right behind the empty instance's fold of a link), each link's held and liveness rows put back behind
its empty fold, and the map's two rewordings and the held rows' advice undone; the map is renumbered.  The result must be the base text byte for byte (worktree paths
normalized).  A removed block must itself be whole: its rows are read against the root's rows of the same fold (vpr text and map rows), its separation rows and payload
separation rows against the root's separation rows.  Anything else is a difference.

Modes.  Default: <base> is before item 17.  --item18: <base> is Part F's tree (item 17 in, item 18 not).  --both: <base> is before item 17, <new> has both.
In --item18 and --both the new file first loses item 18's blocks: `if (...) { unfold acc(Q(V), write) }` over a chain V = loc(member(..), 0).v_T, recognized by the exact head built from
the path (root, links, the first link cell of V's node, read from the predicate's declaration), with its one map row, standing in its statement's run of inserted `unfold`s (the
variables' first, a chain after its shorter prefix) right before a row of the statement's source line, which reads the value unfolded (temporaries written out); and the `unfold`s of variables that are new before a `switch` (their map position is a
`switch` in the source).  Then BOTH files are read by the item-17 inverse and must be equal.  In --item18 a fold's depth may rise, only in a method that lost a block.

Prints per file the methods changed, their depth and number of nested blocks, the blocks removed, then the changed programs; exits 1 on any difference that the mode does not explain.
Files in only one tree are listed and are no difference.

A nested fold of a predicate with no fold on demand of its own in that file (one of a mutual pair) is compared with a root fold of the same predicate in any file of the base
tree (rows, Viper ids and categories; the message texts of those rows are NOT compared): `CROSS:` lines.  What equals none is `OPEN:` and fails the run.
The (C2, payloads) rows stand at every level of a fold with nested blocks, the root too, right before the `fold`, and nowhere in a fold of depth 1.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

HELD_ADVICE = re.compile(r": cerastes folds (one node back|[0-9]+ nodes back here), write `CERASTES_FOLD` for the nodes beyond$")
ADVICE_ONE = ": cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond"
REWORD = [("cerastes folds the open nodes back on demand", "cerastes folds one node back on demand"),
          ("folding it back needs", "folding one node back needs")]
ROOT_HEAD = re.compile(r"^if \(perm\((PL_\w+)\((.*)\)\) < write\) \{$")


class Bad(Exception):
    pass


class Node:
    """A line (close is None) or a block: head line index, child nodes, closing line index."""

    def __init__(self, idx: int, text: str, kids: list["Node"] | None = None, close: int | None = None):
        self.idx, self.text, self.kids, self.close = idx, text, kids, close

    def lines(self) -> list[int]:
        if self.kids is None:
            return [self.idx]
        out = [self.idx]
        for k in self.kids:
            out += k.lines()
        return out + [self.close]


def parse(lines: list[str]) -> list[Node]:
    """The nesting of the file by braces (Viper has no string literals); an `} else {` line stays a line inside its block."""
    root: list[Node] = []
    stack: list[tuple[Node, list[Node], int]] = []
    current = root
    depth = 0
    for i, raw in enumerate(lines):
        s = raw.strip()
        delta = s.count("{") - s.count("}")
        if delta > 0 and s.startswith("if ") and s.endswith("{") and delta == 1:
            node = Node(i, s, [], None)
            current.append(node)
            stack.append((node, current, depth))
            current = node.kids
        elif stack and delta < 0 and depth + delta == stack[-1][2] and s == "}":
            node, parent, _ = stack.pop()
            node.close = i
            current = parent
        else:
            current.append(Node(i, s))
        depth += delta
    if stack:
        raise Bad("unbalanced braces")
    return root


def nested_head(a: str, v: str, q: str) -> str:
    d = ".d_".join(v.rsplit(".v_", 1))
    return "if (((((" + f"{a} != null) && (perm({v}) > none)) && {d}) && ({v} != null)) && (perm({q}({v})) < write)) {{"


def sep_row(a: str) -> re.Pattern[str]:
    return re.compile(r"^assert \(" + re.escape(a) + r" != null\) ==> \(block_of\(" + re.escape(a) + r"\) != block_of\((.*)\)\)$")


def pay_sep_row(a: str) -> re.Pattern[str]:
    return re.compile(r"^assert \(" + re.escape(a) + r" != null\) ==> \(\((.*) != null\) ==> \(block_of\(\1\) != block_of\((.*)\)\)\)$")


def empty_fold_link(node: Node, a: str) -> str | None:
    """The link value V of the empty instance's fold of a link of `a`, or None."""
    if node.kids is None:
        return None
    m = re.match(r"^if \(\(\(" + re.escape(a) + r" != null\) && \(perm\((.*)\) > none\)\) && \((.*) == null\)\) \{$", node.text)
    if not m or m.group(1) != m.group(2):
        return None
    v = m.group(1)
    if not v.startswith(f"loc(member({a}, "):
        return None
    return v


class File:
    def __init__(self, lines: list[str], rows: dict[int, list[list[str]]]):
        self.lines, self.rows = lines, rows

    def msgs(self, idx: int) -> list[list[str]]:
        return self.rows.get(idx + 1, [])


class Body:
    """A fold-on-demand body in BASE order: `items` = [(stripped text, source line index or None)], plus what was found."""

    def __init__(self) -> None:
        self.items: list[tuple[str, int]] = []
        self.links: list[str] = []
        self.link_args: list[str] = []
        self.arg = ""
        self.pred = ""
        self.ptr = ""
        self.deep = 0
        self.blocks = 0
        self.seps: list[tuple[str, int]] = []
        self.pay_seps: list[tuple[str, str, int]] = []
        self.held_lines: list[int] = []
        self.kids: list["Body"] = []


def owns_path(rows: list[list[str]]) -> str:
    """The path of a held row's message: the last backquoted path before ` owns`."""
    for r in rows:
        found = re.findall(r"`([^`]+)` owns", r[5])
        if found:
            return found[-1]
    raise Bad("a held row with no `... owns` message")


def read_body(f: File, kids: list[Node], a: str, q: str, level: int, sites: list[str]) -> Body:
    """The body of the fold over `a` of predicate `q`; level 0 is the root.  Checks everything a body itself can show and returns it in base order."""
    b = Body()
    b.pred, b.ptr = q, a
    if not kids or kids[-1].kids is not None or kids[-1].text != f"fold acc({q}({a}), write)":
        raise Bad(f"line {kids[-1].idx + 1 if kids else 0}: a fold on demand that does not end with its `fold`")
    pos = 0
    if level > 0:
        row = sep_row(a)
        while pos < len(kids) and kids[pos].kids is None and row.match(kids[pos].text):
            b.seps.append((row.match(kids[pos].text).group(1), kids[pos].idx))
            pos += 1
        if [s for s, _ in b.seps] != sites:
            raise Bad(f"line {kids[0].idx + 1}: a nested block's separation rows are against {[s for s, _ in b.seps]}, not the fold's sites {sites}")

    def add(node: Node) -> None:
        for i in node.lines():
            b.items.append((f.lines[i].strip(), i))

    while pos < len(kids) - 1 and empty_fold_link(kids[pos], a) is None:
        if kids[pos].text.startswith("if ((((("):
            raise Bad(f"line {kids[pos].idx + 1}: a nested block that stands behind no empty instance's fold")
        add(kids[pos])
        pos += 1
    segments: list[tuple[str, Node, Node | None]] = []
    while pos < len(kids) - 1:
        v = empty_fold_link(kids[pos], a)
        if v is None:
            break
        empty = kids[pos]
        pos += 1
        nested = None
        if pos < len(kids) - 1 and kids[pos].kids is not None and kids[pos].text.startswith("if ((((("):
            nested = kids[pos]
            pos += 1
        segments.append((v, empty, nested))
        if nested is None:
            # the interleaved form: the held row and the liveness row stand right behind the empty fold
            pos = take_held(f, kids, pos, a, v, b, empty, add)
    have = [n for _, _, n in segments if n is not None]
    if have:
        if len(have) != len(segments):
            raise Bad(f"line {have[0].idx + 1}: a fold with a nested block for some links only")
        for v, empty, nested in segments:
            add(empty)
            # (C1): the held and liveness rows stand behind every nested block, in link order
            pos = take_held(f, kids, pos, a, v, b, None, add)
    if not segments:
        raise Bad(f"line {kids[0].idx + 1}: a fold on demand with no link")
    b.links = [v for v, _, _ in segments]
    # the sibling rows, the payload rows, (nested) the payload separations, and the fold
    tail = kids[pos:-1]
    row = pay_sep_row(a)
    n = 0
    while n < len(tail) and tail[len(tail) - 1 - n].kids is None and row.match(tail[len(tail) - 1 - n].text):
        n += 1
    # (C2, payloads) stands at every level of a hand-over with depth > 1, the root too, and nowhere in a fold of depth 1
    if n and level == 0 and not have:
        raise Bad(f"line {tail[-1].idx + 1}: a payload separation row in a fold with no nested block")
    for node in tail[: len(tail) - n]:
        if node.kids is None and row.match(node.text):
            raise Bad(f"line {node.idx + 1}: a payload separation row that is not right before the fold")
        if node.kids is not None and node.text.startswith("if ((((("):
            raise Bad(f"line {node.idx + 1}: a nested block behind a held row")
        add(node)
    for node in tail[len(tail) - n :]:
        m = row.match(node.text)
        b.pay_seps.append((m.group(1), m.group(2), node.idx))
    if level > 0 or have:
        payloads: list[str] = []
        leaf = re.compile(r"^assert \(" + re.escape(a) + r" != null\) ==> \(\((loc\(member\(" + re.escape(a) + r", \d+\), 0\)\.v_\w+) != null\) ==> ")
        for text, _ in b.items:
            m = leaf.match(text)
            if m and m.group(1) not in b.links and m.group(1) not in payloads:
                payloads.append(m.group(1))
        want = [(m, q_) for m in payloads for q_ in sites]
        if [(m, q_) for m, q_, _ in b.pay_seps] != want:
            raise Bad(f"line {kids[-1].idx + 1}: payload separation rows {[(m, q_) for m, q_, _ in b.pay_seps]}, expected {want}")
    add(kids[-1])
    # the nested blocks themselves
    for i, (v, empty, nested) in enumerate(segments):
        if nested is None:
            continue
        if not nested.kids or nested.kids[-1].kids is not None:
            raise Bad(f"line {nested.idx + 1}: a nested block with no `fold`")
        m = re.match(r"^fold acc\((PL_\w+)\(" + re.escape(v) + r"\), write\)$", nested.kids[-1].text)
        if not m:
            raise Bad(f"line {nested.idx + 1}: a nested block that does not end with the fold of its link's value")
        cq = m.group(1)
        if nested.text != nested_head(a, v, cq):
            raise Bad(f"line {nested.idx + 1}: not item 17's head for the link {v}")
        if f.msgs(nested.idx) or f.msgs(nested.close):
            raise Bad(f"line {nested.idx + 1}: map rows on a nested block's head or end")
        child = read_body(f, nested.kids, v, cq, level + 1, sites)
        child.arg = b.link_args[i]
        if not all(x.startswith(child.arg + "->") for x in child.link_args):
            raise Bad(f"line {nested.idx + 1}: the nested rows' paths {child.link_args} are not below `{child.arg}`")
        b.kids.append(child)
        b.blocks += 1 + child.blocks
    if b.kids:
        depths = {c.deep for c in b.kids}
        if len(depths) != 1:
            raise Bad(f"line {kids[0].idx + 1}: nested blocks of one node with different depths")
        b.deep = 1 + depths.pop()
    return b


def take_held(f: File, kids: list[Node], pos: int, a: str, v: str, b: Body, empty: Node | None, add) -> int:
    """The held row and the liveness row of the link `v` at kids[pos]; in the interleaved form the empty fold goes first."""
    if empty is not None:
        add(empty)
    held = re.compile(r"^assert \(" + re.escape(a) + r" != null\) ==> \(perm\((PL_\w+)\(" + re.escape(v) + r"\)\) >= write\)$")
    live = f"assert ({a} != null) ==> (({v} != null) ==> (perm(lvloc(block_of({v})).lv) == write))"
    if pos + 1 >= len(kids) or kids[pos].kids is not None or not held.match(kids[pos].text) or kids[pos + 1].text != live:
        raise Bad(f"line {kids[min(pos, len(kids) - 1)].idx + 1}: the held and liveness rows of the link {v} are not here")
    b.held_lines.append(kids[pos].idx)
    b.link_args.append(owns_path(f.msgs(kids[pos].idx)))
    add(kids[pos])
    add(kids[pos + 1])
    return pos + 2


def check_pay_seps(f: File, root: Body, b: Body, root_seps: list[tuple[str, int]]) -> None:
    """The map entries of `b`'s payload separation rows: the root's separation row against the same site, naming the payload's allocation in place of what the root instance owns."""
    for k, (_, _, j) in enumerate(b.pay_seps):
        i = root_seps[k % len(root_seps)][1]
        x, y = f.msgs(j), f.msgs(i)
        if len(x) != len(y) or not x:
            raise Bad(f"line {j + 1}: a payload separation row's map entries")
        for r, s in zip(x, y):
            owns = re.search(r"the \w+ `" + re.escape(root.arg) + r"` owns", s[5])
            if owns is None:
                raise Bad(f"line {i + 1}: a separation row's text that names no instance over `{root.arg}`: {s[5]}")
            pattern = re.escape(s[5]).replace(re.escape(owns.group(0)), r"the allocation `" + re.escape(b.arg) + r"->\w+` points to")
            if r[:5] != s[:5] or r[6:] != s[6:] or not re.fullmatch(pattern, r[5]):
                raise Bad(f"line {j + 1}: a payload separation row's map entry: {r} against {s}")


def canon(f: File, b: Body) -> str:
    """A fold's rows in base order, independent of its file: the pointer written `@`, the ids of predicates and structures dropped, with each row's Viper id and category."""
    rows = [(re.sub(r"(PL_\w+?)__\d+", r"\1", re.sub(r"struct_\d+_", "struct_", text.replace(b.ptr, "@"))), [r[:2] for r in f.msgs(i)]) for text, i in b.items]
    return repr(rows)


def root_folds(f: File) -> list[tuple[Node, Body, list[tuple[str, int]]]]:
    """Every fold on demand of the file that stands in no other: its block, its body and the separation rows of its hand-over."""
    folds: list[tuple[Node, list[Node], int]] = []
    find_folds(parse(f.lines), folds)
    roots = []
    for node, siblings, at in folds:
        m = ROOT_HEAD.match(node.text)
        q, a = m.group(1), m.group(2)
        sites = root_sites(f, siblings, at, a)
        body = read_body(f, node.kids, a, q, 0, [s for s, _ in sites])
        body.arg = body.link_args[0].rsplit("->", 1)[0]
        roots.append((node, body, sites))
    return roots


def cross_check(base: Path, pending: dict[tuple[str, str], set[str]]) -> tuple[list[str], list[str]]:
    """The nested folds of a predicate that has no root fold in their own file (a mutual pair), against a root fold of that predicate in ANY file of the base tree.  `pending`:
    (file, predicate without its id) -> the `canon` of its nested copies.  Returns (what was closed, what is still open)."""
    library: dict[str, dict[str, str]] = {}
    want = {q for _, q in pending}
    for path in sorted(base.rglob("*.vpr")):
        text = path.read_text()
        if not any(f"fold acc({q}__" in text for q in want):
            continue
        try:
            f = File(text.split("\n"), read_map(Path(str(path) + ".map")))
            for _, body, _ in root_folds(f):
                q = re.sub(r"__\d+$", "", body.pred)
                if q in want:
                    library.setdefault(q, {}).setdefault(canon(f, body), str(path.relative_to(base)))
        except Bad:
            continue  # a base file this tool cannot read gives nothing to compare with
    closed: list[str] = []
    open_: list[str] = []
    for (rel, q), copies in sorted(pending.items()):
        known = library.get(q, {})
        missing = [c for c in copies if c not in known]
        if missing:
            open_.append(f"{rel}: {len(missing)} form(s) of a nested fold of {q} equal no root fold of it in the base tree")
        else:
            closed.append(f"{rel}: the nested folds of {q} equal a root fold of it in {', '.join(sorted({known[c] for c in copies}))} (rows, Viper ids and categories; not the message texts)")
    return closed, open_


def check_whole(f: File, root: Body, b: Body, templates: dict[str, list[Body]], level: int, depth: int, pending: set[tuple[str, str]], root_seps: list[tuple[str, int]]) -> None:
    """A nested body `b` against the root's rows of the same predicate: the vpr text after substituting the pointers, and the map rows after substituting the paths."""
    interleaved = not b.kids
    for line in b.held_lines:
        for r in f.msgs(line):
            m = HELD_ADVICE.search(r[5])
            want = None if not interleaved else (f"{depth} nodes back here" if depth > 1 else "one node back")
            got = m.group(1) if m else None
            if got != want:
                raise Bad(f"line {line + 1}: a held row's advice is `{got}`, expected `{want}`")
    same_fold = b.pred == root.pred
    if same_fold:
        template = root
    else:
        found = templates.get(b.pred)
        if found:
            template = found[0]
        else:
            # compared here with the file's other nested copies, and in `cross_check` with a root fold of another file
            pending.add((re.sub(r"__\d+$", "", b.pred), canon(f, b)))
            template = templates.setdefault("nested " + b.pred, [b])[0]
    mine = [t.replace(b.ptr, template.ptr) for t, _ in b.items]
    theirs = [t for t, _ in template.items]
    if mine != theirs:
        k = next((k for k, (x, y) in enumerate(zip(mine, theirs)) if x != y), min(len(mine), len(theirs)))
        raise Bad(f"line {b.items[min(k, len(b.items) - 1)][1] + 1}: a nested fold of {b.pred} is not the root's fold row for row ({len(mine)} rows against {len(theirs)}; first difference at row {k})")
    if same_fold:
        for (_, j), (_, i) in zip(b.items, template.items):
            mine_rows = [list(r) for r in f.msgs(j)]
            for r in mine_rows:
                r[5] = HELD_ADVICE.sub("", r[5]).replace("`" + b.arg, "`" + root.arg)
            their_rows = [list(r) for r in f.msgs(i)]
            for r in their_rows:
                r[5] = HELD_ADVICE.sub("", r[5])
            if mine_rows != their_rows:
                raise Bad(f"line {j + 1}: a nested row's map entry is not the root's over the longer path (root line {i + 1}): {mine_rows} / {their_rows}")
    # separation rows and payload separation rows read as the root's separation rows over the longer path
    if len(b.seps) != len(root_seps):
        raise Bad(f"line {b.items[0][1] + 1}: {len(b.seps)} separation rows, the root has {len(root_seps)}")
    for (_, j), (_, i) in zip(b.seps, root_seps):
        x, y = [list(r) for r in f.msgs(j)], [list(r) for r in f.msgs(i)]
        for r in x:
            r[5] = r[5].replace("`" + b.arg, "`" + root.arg)
        if x != y:
            raise Bad(f"line {j + 1}: a nested separation row's map entry is not the root's over the longer path: {x} / {y}")
    check_pay_seps(f, root, b, root_seps)
    for c in b.kids:
        check_whole(f, root, c, templates, level + 1, depth, pending, root_seps)


def root_sites(f: File, siblings: list[Node], at: int, a: str) -> list[tuple[str, int]]:
    """The separation rows over `a` of the hand-over whose fold stands at siblings[at]: walking back over fold blocks, empty instances and separation rows."""
    k = at - 1
    while k >= 0 and siblings[k].kids is not None and (ROOT_HEAD.match(siblings[k].text) or re.match(r"^if \(.* == null\) \{$", siblings[k].text)):
        k -= 1
    out: list[tuple[str, int]] = []
    any_sep = re.compile(r"^assert \((.*) != null\) ==> \(block_of\(\1\) != block_of\((.*)\)\)$")
    while k >= 0 and siblings[k].kids is None and any_sep.match(siblings[k].text):
        m = sep_row(a).match(siblings[k].text)
        if m:
            out.append((m.group(1), siblings[k].idx))
        k -= 1
    return out[::-1]


def find_folds(nodes: list[Node], out: list[tuple[Node, list[Node], int]]) -> None:
    for k, n in enumerate(nodes):
        if n.kids is None:
            continue
        m = ROOT_HEAD.match(n.text)
        if m and n.kids and n.kids[-1].kids is None and n.kids[-1].text == f"fold acc({m.group(1)}({m.group(2)}), write)":
            out.append((n, nodes, k))
        else:
            find_folds(n.kids, out)


def read_map(path: Path, raw: dict[int, list[str]] | None = None) -> dict[int, list[list[str]]]:
    rows: dict[int, list[list[str]]] = {}
    for line in path.read_text().split("\n"):
        if not line:
            continue
        fields = line.split("\t")
        if len(fields) < 6 or not fields[0].isdigit():
            raise Bad(f"{path.name}: a map line that is no row: {line[:80]}")
        rows.setdefault(int(fields[0]), []).append([norm(x) for x in fields[1:]])
        if raw is not None:
            # (file, line, col) as written, to read the source at a row
            raw[int(fields[0])] = fields[3:6]
    return rows


ROOTS = re.compile(r"/home/[\w.-]+/(?:[\w.-]+/)*?\.claude/worktrees/s13/(?:build/s13/s1/(?:[\w.-]+/)*?)?(?=(?:tests|doc|third_party|include)/)")


def norm(s: str) -> str:
    return ROOTS.sub("W/", s)


CHAIN_STEP = re.compile(r"^loc\(member\((.+), (\d+)\), 0\)\.(v_\w+)$")
IDENT = re.compile(r"^[A-Za-z_]\w*$")
UNFOLD_LINE = re.compile(r"^unfold acc\((PL_\w+)\((.+)\), write\)$")
PRED_DECL = re.compile(r"^predicate (PL_\w+)\((\w+): Ref\) \{$")


def parse_chain(e: str) -> tuple[str, list[tuple[int, str, str]]] | None:
    """(root, [(member, field, value text)] from the root) when `e` is a chain of one or more link cells over an identifier."""
    steps: list[tuple[int, str, str]] = []
    while True:
        m = CHAIN_STEP.match(e)
        if not m:
            break
        steps.append((int(m.group(2)), m.group(3), e))
        e = m.group(1)
    return (e, steps[::-1]) if steps and IDENT.match(e) else None


def pred_links(lines: list[str]) -> dict[str, list[tuple[int, str, str]]]:
    """Per list predicate its links in order: (member, field, the link's predicate), from its declaration."""
    out: dict[str, list[tuple[int, str, str]]] = {}
    for i, line in enumerate(lines):
        m = PRED_DECL.match(line)
        if not m or i + 1 >= len(lines):
            continue
        app = re.compile(r"acc\((PL_\w+)\(loc\(member\(" + m.group(2) + r", (\d+)\), 0\)\.(v_\w+)\), write\)")
        out[m.group(1)] = [(int(k), field, q) for q, k, field in app.findall(lines[i + 1])]
    return out


def first_link(links: dict[str, list[tuple[int, str, str]]], q: str, v: str) -> str:
    if not links.get(q):
        raise Bad(f"`{q}`: no predicate declaration with a link")
    k, field, _ = links[q][0]
    return f"loc(member({v}, {k}), 0).{field}"


def var_head(links, q: str, v: str) -> str:
    return f"if ((({v} != null) && (perm({first_link(links, q, v)}) == none)) && (perm({q}({v})) >= write)) {{"


def chain_head(links, q: str, root: str, cells: list[str]) -> str:
    g = f"{root} != null"
    for c in cells:
        g = f"(({g}) && (perm({c}) > none)) && ({c} != null)"
    return f"if ((({g}) && (perm({first_link(links, q, cells[-1])}) == none)) && (perm({q}({cells[-1]})) >= write)) {{"


class Ins:
    """An inserted `unfold` block: the node, the predicate, the unfolded value, its chain (None for a variable) and its position (file, line, col)."""

    def __init__(self, node: Node, q: str, e: str, chain, pos: tuple[str, str, str]):
        self.node, self.q, self.e, self.chain, self.pos = node, q, e, chain, pos


def inserted(f: File, links, node: Node) -> Ins | None:
    """The block as item 6's or item 18's inserted `unfold`, or None when it is no `if` over one `unfold` alone.  A chain must be whole: head, one map row."""
    if node.kids is None or len(node.kids) != 1 or node.kids[0].kids is not None:
        return None
    m = UNFOLD_LINE.match(node.kids[0].text)
    if not m:
        return None
    q, e = m.group(1), m.group(2)
    line = node.kids[0].idx
    rows = f.msgs(line)
    if len(rows) != 1 or rows[0][:2] != ["unfold.failed", "internal"]:
        raise Bad(f"line {line + 1}: an inserted `unfold` has one map row, `unfold.failed` internal: {rows}")
    if f.msgs(node.idx) or f.msgs(node.close):
        raise Bad(f"line {node.idx + 1}: map rows on an inserted block's head or end")
    pos = tuple(rows[0][2:5])
    chain = None
    if IDENT.match(e):
        want = var_head(links, q, e)
    else:
        chain = parse_chain(e)
        if chain is None:
            raise Bad(f"line {line + 1}: an `unfold` in a block over neither a variable nor a chain: {e[:120]}")
        root, steps = chain
        cells = [c for _, _, c in steps]
        # each step is a link of the node the step before reaches, and the last one's predicate is `q`
        reach = {q}
        for k, field, _ in steps[:0:-1]:
            reach = {p for p, ls in links.items() if any((k, field) == (j, g) and c in reach for j, g, c in ls)}
            if not reach:
                raise Bad(f"line {line + 1}: the chain's step ({k}, {field}) is no link to the predicate it unfolds")
        want = chain_head(links, q, root, cells)
        msg = re.match(r"^internal check: Viper's own unfold of the (?:list|tree|nodes) `([A-Za-z_]\w*)((?:->[A-Za-z_]\w*)+)` owns$", rows[0][5])
        if not msg or msg.group(2).count("->") != len(steps) or not re.match(r"^[pv]_" + msg.group(1) + r"__\d+$", root):
            raise Bad(f"line {line + 1}: the map text of a chain `unfold` does not name the chain {e[:80]}: {rows[0][5]}")
    if node.text != want:
        raise Bad(f"line {node.idx + 1}: not the inserted block's head over {e[:80]}")
    return Ins(node, q, e, chain, pos)


def source_at(rel: str, raw: dict[int, list[str]], idx: int) -> str:
    """The C text at the map position of the row on Viper line `idx`."""
    path, line, col = raw[idx + 1]
    try:
        return Path(path).read_text().split("\n")[int(line) - 1][int(col) - 1 :]
    except (OSError, IndexError, ValueError) as e:
        raise Bad(f"{rel}: line {idx + 1}: the source at {path}:{line}:{col} cannot be read: {e}")


def first_row(f: File, nodes: list[Node]) -> tuple[str, str] | None:
    """(file, source line) of the first mapped line of the nodes, in order."""
    for n in nodes:
        for i in n.lines():
            for r in f.msgs(i):
                return r[2], r[3]
    return None


def read_by_statement(f: File, after: list[Node], line: str) -> list[str]:
    """The Viper lines of the statement of source line `line` that stand in `after`, each temporary written out as what was assigned to it: what the statement reads."""
    temps: dict[str, str] = {}
    out: list[str] = []
    for n in after:
        for i in n.lines():
            rows = f.msgs(i)
            if rows and all(r[3] != line for r in rows):
                return out
            text = re.sub(r"\bt__\d+\b", lambda m: temps.get(m.group(0), m.group(0)), f.lines[i].strip())
            out.append(text)
            m = re.match(r"^(t__\d+) := (.*)$", f.lines[i].strip())
            if m:
                temps[m.group(1)] = text.split(" := ", 1)[1]
    return out


def strip18(rel: str, lines: list[str], rows, raw, switches: bool = True) -> tuple[list[str], dict[int, list[list[str]]], list[tuple[str, str]]]:
    """The file without item 18's blocks, the map renumbered, and [(method, the unfolded value)] of what was removed.  `switches` False: chains only (no source is read)."""
    f = File(lines, rows)
    links = pred_links(lines)
    drop: set[int] = set()
    removed: list[tuple[str, str]] = []

    def walk(nodes: list[Node]) -> None:
        k = 0
        while k < len(nodes):
            first = inserted(f, links, nodes[k])
            if first is None:
                if nodes[k].kids is not None:
                    walk(nodes[k].kids)
                k += 1
                continue
            run = [first]
            k += 1
            while k < len(nodes):
                nxt = inserted(f, links, nodes[k])
                if nxt is None or nxt.pos != first.pos:
                    break
                run.append(nxt)
                k += 1
            take(run, nodes[k:])

    def take(run: list[Ins], after: list[Node]) -> None:
        at = run[0].node.idx + 1
        if len({u.e for u in run}) != len(run):
            raise Bad(f"line {at}: two inserted `unfold`s over one value before one statement")
        seen: set[str] = set()
        chains = False
        for u in run:
            if u.chain is None:
                if chains:
                    raise Bad(f"line {u.node.idx + 1}: a variable's `unfold` behind a chain's")
            else:
                chains = True
                root, steps = u.chain
                if len(steps) > 1 and steps[-2][2] not in seen:
                    raise Bad(f"line {u.node.idx + 1}: a chain `unfold` with no `unfold` of its shorter prefix before it")
            seen.add(u.e)
        is_switch = switches and source_at(rel, raw, run[0].node.kids[0].idx).startswith("switch")
        gone = [u for u in run if u.chain is not None or is_switch]
        if not gone:
            return
        nxt = first_row(f, after)
        if nxt != (run[0].pos[0], run[0].pos[1]):
            raise Bad(f"line {at}: item 18's `unfold`s of source line {run[0].pos[1]} do not stand before a row of that line (next: {nxt})")
        read = read_by_statement(f, after, run[0].pos[1])
        for u in gone:
            if u.chain is not None and not any(u.e in t for t in read):
                raise Bad(f"line {u.node.idx + 1}: the statement behind a chain `unfold` does not read its value {u.e[:120]}")
            drop.update(u.node.lines())
            removed.append((method_of(lines, u.node.idx), u.e))

    walk(parse(lines))
    kept = [i for i in range(len(lines)) if i not in drop]
    out_rows = {n + 1: rows[i + 1] for n, i in enumerate(kept) if i + 1 in rows}
    return [lines[i] for i in kept], out_rows, removed


def method_of(lines: list[str], idx: int) -> str:
    for i in range(idx, -1, -1):
        m = re.match(r"(?:method|predicate|function) (\w+)", lines[i])
        if m:
            return m.group(1)
    return "?"


def flatten(rel: str, new_lines: list[str], rows: dict[int, list[list[str]]], pending: set[tuple[str, str]]):
    """Item 17's inverse over one file: its lines with every fold on demand in the form of depth 1, the map renumbered, and [(method, depth, nested blocks)] of its root folds in order."""
    f = File(new_lines, rows)
    roots = root_folds(f)
    templates: dict[str, list[Body]] = {}
    for _, body, sites in roots:
        templates.setdefault(body.pred, []).append(body)
        check_pay_seps(f, body, body, sites)
    changed: list[tuple[str, int, int]] = []
    drop: set[int] = set()
    replace: dict[int, list[tuple[str, int]]] = {}
    for node, body, sites in roots:
        if not body.kids:
            changed.append((method_of(new_lines, node.idx), 1, 0))
            continue
        depth = 1 + body.deep
        for c in body.kids:
            check_whole(f, body, c, templates, 1, depth, pending, sites)
        for line in body.held_lines:
            for r in f.msgs(line):
                if HELD_ADVICE.search(r[5]) or not r[5].endswith(" owns"):
                    raise Bad(f"{rel}: line {line + 1}: the root's held row at depth {depth} is to end after `owns`: {r[5]}")
        changed.append((method_of(new_lines, node.idx), depth, body.blocks))
        replace[node.idx + 1] = body.items
        for i in node.lines()[1:-1]:
            drop.add(i)
    # the normalized file: the root folds' bodies in base order, everything else as it stands
    out: list[tuple[str, int, bool]] = []
    for i, line in enumerate(new_lines):
        if i in drop:
            continue
        out.append((line, i, False))
        if i + 1 in replace:
            for _, j in replace[i + 1]:
                out.append((new_lines[j], j, True))
    held_root = {line for _, body, _ in roots if body.kids for line in body.held_lines}
    renumbered: dict[int, list[list[str]]] = {}
    for n, (_, j, deepened) in enumerate(out):
        rows = [list(r) for r in f.msgs(j)]
        if deepened:
            for r in rows:
                for x, y in REWORD:
                    r[5] = r[5].replace(x, y)
                if j in held_root:
                    r[5] += ADVICE_ONE
        if rows:
            renumbered[n + 1] = rows
    return [t for t, _, _ in out], renumbered, changed


def check(base: Path, new: Path, rel: str, pending: set[tuple[str, str]], mode: str) -> list[str]:
    """What the mode changed in `rel`, one string per change; raises Bad on any other difference."""
    old_lines = (base / rel).read_text().split("\n")
    new_lines = (new / rel).read_text().split("\n")
    new_raw: dict[int, list[str]] = {}
    new_rows = read_map(new / (rel + ".map"), new_raw)
    old_raw: dict[int, list[str]] = {}
    old_rows = read_map(base / (rel + ".map"), old_raw)
    removed: list[tuple[str, str]] = []
    old_folds: list[tuple[str, int, int]] = []
    if mode != "17":
        # <base> has no block of item 18: reading it with the same function proves it
        if strip18(rel, old_lines, old_rows, old_raw, switches=False)[2]:
            raise Bad(f"{rel}: the base file already has a block of item 18")
        new_lines, new_rows, removed = strip18(rel, new_lines, new_rows, new_raw)
        old_lines, old_rows, old_folds = flatten(rel, old_lines, old_rows, set())
    out, renumbered, folds = flatten(rel, new_lines, new_rows, pending)
    what = {"17": "item 17", "18": "item 18", "both": "items 17 and 18"}[mode]
    if out != old_lines:
        k = next((k for k, (x, y) in enumerate(zip(out, old_lines)) if x != y), min(len(out), len(old_lines)))
        raise Bad(f"{rel}: the vpr differs beyond {what} at base line {k + 1} ({len(out)} lines after the inverse, {len(old_lines)} in the base): new `{out[k].strip()[:160] if k < len(out) else '<end>'}` base `{old_lines[k].strip()[:160] if k < len(old_lines) else '<end>'}`")
    if renumbered != old_rows:
        bad = sorted(set(renumbered) | set(old_rows))
        k = next(k for k in bad if renumbered.get(k) != old_rows.get(k))
        raise Bad(f"{rel}.map: the map differs at base line {k}: new {renumbered.get(k)} base {old_rows.get(k)}")
    changed: list[str] = []
    if mode == "18":
        # the two files are equal after the inverses, so their root folds pair up in order
        opened = {m for m, _ in removed}
        for (m, d, n), (_, d0, _) in zip(folds, old_folds):
            if d == d0:
                continue
            if d < d0 or m not in opened:
                raise Bad(f"{rel}: {m}: a fold's depth goes from {d0} to {d}" + ("" if m in opened else " in a method that item 18 opens nothing in"))
            changed.append(f"{m} d={d0}->{d} blocks={n}")
    else:
        changed += [f"{m} d={d} blocks={n}" for m, d, n in folds if d > 1]
    for m in sorted({m for m, _ in removed}):
        changed.append(f"{m} -{sum(1 for x, _ in removed if x == m)} unfold")
    return changed


def tree(d: Path) -> set[str]:
    return {str(p.relative_to(d)) for p in d.rglob("*.vpr")}


def main(argv: list[str]) -> int:
    mode = "17"
    if len(argv) > 1 and argv[1] in ("--item18", "--both"):
        mode = "18" if argv[1] == "--item18" else "both"
        argv = argv[:1] + argv[2:]
    if len(argv) != 3:
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    base, new = Path(argv[1]), Path(argv[2])
    bt, nt = tree(base), tree(new)
    if not bt or not nt:
        print("no .vpr file in one of the trees", file=sys.stderr)
        return 2
    bad: list[str] = []
    changed: list[str] = []
    pending: dict[tuple[str, str], set[str]] = {}
    for rel in sorted(bt & nt):
        same = (base / rel).read_bytes() == (new / rel).read_bytes()
        bm, nm = base / (rel + ".map"), new / (rel + ".map")
        if same and norm(bm.read_text()) == norm(nm.read_text()):
            continue
        try:
            waiting: set[tuple[str, str]] = set()
            found = check(base, new, rel, waiting, mode)
            for q, form in waiting:
                pending.setdefault((rel, q), set()).add(form)
            if not found:
                raise Bad(f"{rel}: differs, and nothing in it is the mode's change")
            changed.append(rel)
            print(f"{rel}: " + ", ".join(found))
        except Bad as e:
            bad.append(str(e) if str(e).startswith(rel) else f"{rel}: {e}")
    programs = sorted({re.sub(r"\.(c23|c17|c11|c\+\+20)\.vpr$", "", r) for r in changed})
    what = {"17": "item 17", "18": "item 18", "both": "items 17 and 18"}[mode]
    print(f"compared {len(bt & nt)} .vpr files; changed by {what}: {len(changed)} files of {len(programs)} programs")
    for p in programs:
        print("  ", p)
    closed, open_ = cross_check(base, pending) if pending else ([], [])
    for n in closed:
        print("CROSS:", n)
    for n in open_:
        print("OPEN:", n)
    for label, only in (("only in base", sorted(bt - nt)), ("only in new", sorted(nt - bt))):
        print(f"{label}: {len(only)}")
        for x in only[:50]:
            print("  ", x)
    print(f"NOT {what}: {len(bad)}")
    for b in bad:
        print("  ", b)
    return 1 if bad or open_ else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
