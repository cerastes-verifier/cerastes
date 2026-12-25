#!/usr/bin/env python3
"""unwand.py <base> <new>: record 0077's inverse (S14, plan §3 "Proofs").  <base> and <new> are two regeneration directories, or two .vpr files.

For every .vpr (and .vpr.map) that both sides hold and that differs, take out of <new> exactly what record 0077 items 2 to 7 insert for a K1 kept walk and compare what is left, and its map
(renumbered), with <base> byte for byte (worktree paths normalized).  Every inserted shape is named positively below; a line that is none of them stays, so that the comparison fails.

Shapes (N the walk's number, X its cursor, W(a, b) = `acc(PW_p(a), write) --* acc(PW_p(b), write)`):
  wrapper     `predicate PW_p(x: Ref) { acc(PL_p(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write)) }` and the blank line before it
  ghost       `var w_h_N: Ref` (w_p_N, w_c_N) and behind w_c_N `var w_r_N: Bool` (question 1417); resets `w_h_N := null`, `w_r_N := false`, at the method's level and at the top of the body of each loop around
              the walk, and nowhere else
  entry       `w_h_N := X`, `w_r_N := true`, `package W(X, w_h_N)` (no script), labels, the loop
  invariant   `invariant W(X, w_h_N)`, the last invariant
  begin       `w_p_N := X`, the first statement of the walk's body
  step        `if (X != w_p_N) {` the rows of the fold of P(w_p_N) with THE LINK ROW `assert (w_p_N != null) && ((X == <member of w_p_N>) || ...)` after the block rows, its nested blocks, the held, sibling
              and payload rows, the row of w_p_N's liveness, and `package W(X, w_h_N)` with its four-line script `}`
  jump-step   the fold on demand over X, its two rows, the step, `w_c_N := X`
  exit        `w_c_N := X` behind `label l_brk__k` and its splits
  give-back   `if (w_r_N && (perm(W(w_c_N, w_h_N)) > none)) {` fold on demand over w_c_N, two rows, `fold`, `apply`, `unfold` }
  rows        the walk's `forperm` over its wand (its own back edge), the `:: false` wand and wrapper rows, the K1 row over w_h_N with the exemption of the list row beside it
Wholeness: the folds on demand of one walk (the body's own, a jump's, a give-back's) are one text but for the pointer; the step's rows are that fold's, in order, but for the pointer, without the folds of
an empty instance at its root and without its last `fold`, with the link row and the liveness row added; the map's categories and positions are the record's.  A dropped or altered inserted row is thereby
reported.  The link row's links are read from the cursor's assignments in the walk's body.  Where a give-back stands is not derivable from the text (record 0077 item 13; `viper_mutate.py` and the tests are the check).

A self-test case's `.vpr` names the line that fails in its header (`// expect: error <id> @ L<n>`): a line that is kept is renumbered; a line the walk inserted is accepted only when it is a `leak` row, and
the move is printed (the K1 row reports a list that the walk kept and the function drops, before the rows that did).

Prints per changed file what was removed, per method and walk, with the source lines; exits 1 on any difference that it does not explain.
"""
from __future__ import annotations

import collections
import re
import sys
from pathlib import Path


class Node:
    """A line (kids is None) or a block: the head line, the child nodes, the closing line."""

    def __init__(self, idx: int, text: str, kids: list["Node"] | None = None):
        self.idx, self.text, self.kids, self.close = idx, text, kids, None

    def lines(self) -> list[int]:
        if self.kids is None:
            return [self.idx]
        out = [self.idx]
        for k in self.kids:
            out += k.lines()
        return out + ([self.close] if self.close is not None else [])


def parse(lines: list[str]) -> list[Node]:
    """Any line that opens one brace more than it closes starts a block; a line `}` that closes it ends it.  `} else {` stays a line inside its block."""
    root: list[Node] = []
    stack: list[Node] = []
    for i, raw in enumerate(lines):
        s = raw.strip()
        delta = s.count("{") - s.count("}")
        here = stack[-1].kids if stack else root
        if delta == 1:
            node = Node(i, s, [])
            here.append(node)
            stack.append(node)
        elif delta == -1 and s == "}" and stack:
            stack.pop().close = i
        elif delta == 0:
            here.append(Node(i, s))
        else:
            raise ValueError(f"line {i + 1}: braces this tool cannot read: {s[:120]}")
    if stack:
        raise ValueError("unbalanced braces")
    return root


ROOTS = re.compile(r"/home/[\w.-]+/(?:[\w.-]+/)*?\.claude/worktrees/s14/(?:build/s14/s1/(?:[\w.-]+/)*?)?(?=(?:tests|doc|third_party|include|internal)/)")


def norm(s: str) -> str:
    return ROOTS.sub("W/", s)


def read_map(path: Path) -> dict[int, list[list[str]]]:
    rows: dict[int, list[list[str]]] = {}
    for line in path.read_text().split("\n"):
        if not line:
            continue
        f = line.split("\t")
        if len(f) < 6 or not f[0].isdigit():
            raise ValueError(f"{path.name}: a map line that is no row: {line[:80]}")
        rows.setdefault(int(f[0]), []).append([norm(x) for x in f[1:]])
    return rows


def atoms(s: str, op: str) -> list[str]:
    """The operands of a tree of `op` in Viper's fully parenthesized text, the outer parentheses of each gone."""
    depth = 0
    for i, c in enumerate(s):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and s.startswith(op, i):
            return atoms(s[:i], op) + atoms(s[i + len(op):], op)
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            depth += c == "("
            depth -= c == ")"
            if depth == 0:
                break
        if i == len(s) - 1:
            return atoms(s[1:-1], op)
    return [s]


IDENT = r"[A-Za-z_]\w*"
BEGIN = re.compile(r"w_p_\d+ := " + IDENT)
RESET = re.compile(r"w_[hpc]_\d+ := null|w_r_\d+ := false")
NULL_FOLD = re.compile(r"fold acc\(PL_\w+\(null\), write\)")
PASSED = ": the node this iteration passed cannot be closed: "
ONE_NODE = ": a kept walk passes one node an iteration, and that node must still point to the next"
GIVE_BACK = "cannot put the list back together after the loop at line "
EXPECT = re.compile(r"(// expect: .* @ L)(\d+)")


class Walk:
    def __init__(self, n: str):
        self.n = n
        self.cursor: str | None = None
        self.pred: str | None = None
        self.counts: collections.Counter = collections.Counter()
        self.loops: tuple[int, ...] | None = None  # the loop bodies around the walk's own `begin`, its own body last
        self.where: dict[str, list[str]] = collections.defaultdict(list)
        self.folds: list[tuple[str, Node, str]] = []  # (kind, the fold on demand's block, its pointer)
        self.rows_of_jumps: list[tuple[list[Node], str]] = []  # the two rows behind a fold on demand, and the pointer
        self.gives: list[tuple[Node, str]] = []  # (the give-back block, its pointer)
        self.steps: list[dict] = []
        self.resets: list[tuple[str, tuple[int, ...], int]] = []  # (ghost kind, loops, line)


class Inverse:
    def __init__(self, lines: list[str], rows: dict[int, list[list[str]]] | None):
        self.lines, self.rows = lines, rows
        self.drop: set[int] = set()
        self.problems: list[str] = []
        self.walks: dict[tuple[str, str], Walk] = {}  # (method, N)
        self.wrappers: list[str] = []
        self.endrows: list[tuple[str, int, str]] = []
        self.rowlists: list[dict] = []  # every sibling list
        self.bodies: dict[int, Node] = {}  # a loop body by its head line
        self.g = {k: rf"w_{k}_(\d+)" for k in "hpcr"}
        self.wand = rf"acc\((PW_\w+)\(({IDENT})\), write\) --\* acc\((PW_\w+)\(({IDENT})\), write\)"

    # ------------------------------------------------------------------ helpers
    def ghost(self, kind: str, n: str) -> str:
        return f"w_{kind}_{n}"

    def bad(self, idx: int, msg: str) -> None:
        self.problems.append(f"line {idx + 1}: {msg}: {self.lines[idx].strip()[:170]}")

    def src(self, idxs: list[int]) -> str:
        if self.rows:
            for i in idxs:
                for r in self.rows.get(i + 1, []):
                    return f"{Path(r[2]).name}:{r[3]}"
        return f"vpr:{idxs[0] + 1}"

    def walk_of(self, method: str, n: str) -> Walk:
        key = (method, n)
        if key not in self.walks:
            self.walks[key] = Walk(n)
        return self.walks[key]

    def note(self, method: str, n: str, kind: str, idxs: list[int]) -> None:
        w = self.walk_of(method, n)
        w.counts[kind] += 1
        w.where[kind].append(self.src(idxs))

    def entries(self, idx: int) -> list[list[str]]:
        return [] if self.rows is None else self.rows.get(idx + 1, [])

    def check_map(self, idx: int, what: str, category: str, part: str = "") -> None:
        """Each map entry of line `idx` has the category, and its text holds `part`; an `assert` has an entry."""
        if self.rows is None:
            return
        for r in self.entries(idx):
            if r[1] != category:
                self.bad(idx, f"{what} with category `{r[1]}`, expected `{category}`")
            elif part and part not in r[5]:
                self.bad(idx, f"{what} whose text does not hold `{part.strip(': ')}`")
        if not self.entries(idx) and self.lines[idx].strip().startswith("assert "):
            self.bad(idx, f"{what} with no map entry")

    def take(self, idxs: list[int], category: str | None = None, what: str = "") -> None:
        self.drop.update(idxs)
        if category:
            for i in idxs:
                self.check_map(i, what, category)

    def wand_of(self, s: str, pre: str = "", post: str = "") -> tuple[str, str, str] | None:
        """(predicate, a, b) when `s` is `pre` W(a, b) `post`."""
        m = re.fullmatch(re.escape(pre) + self.wand + re.escape(post), s)
        if not m or m.group(1) != m.group(3):
            return None
        return m.group(1), m.group(2), m.group(4)

    def flat(self, nodes: list[Node], pointer: str) -> list[tuple[str, int]]:
        return [(re.sub(rf"\b{re.escape(pointer)}\b", "@", self.lines[i].strip()), i) for n in nodes for i in n.lines()]

    # ------------------------------------------------------------------ the fold on demand and its two rows
    def fod_at(self, sibs: list[Node], k: int, ptr: str) -> int:
        """sibs[k] is `if (perm(PL_p(ptr)) < write) {`: the number of siblings (3) of the fold on demand with its two rows, or 0."""
        if k + 2 >= len(sibs) or sibs[k].kids is None:
            return 0
        m = re.fullmatch(rf"if \(perm\((PL_\w+)\({ptr}\)\) < write\) \{{", sibs[k].text)
        if not m:
            return 0
        a, b = sibs[k + 1], sibs[k + 2]
        if a.kids is not None or b.kids is not None:
            return 0
        if a.text != f"assert perm({m.group(1)}({ptr})) >= write":
            return 0
        if b.text != f"assert ({ptr} != null) ==> (perm(lvloc(block_of({ptr})).lv) == write)":
            return 0
        return 3

    # ------------------------------------------------------------------ the step
    def step_head(self, node: Node) -> tuple[str, str] | None:
        """(X, N) when the node is a block `if (X != w_p_N) {`."""
        if node.kids is None:
            return None
        m = re.fullmatch(rf"if \(({IDENT}) != {self.g['p']}\) \{{", node.text)
        return (m.group(1), m.group(2)) if m else None

    def script_ok(self, pkg: Node, x: str, n: str) -> bool:
        wh, wp = self.ghost("h", n), self.ghost("p", n)
        w = self.wand_of(pkg.text, "package ", " {")
        if not w or w[1] != x or w[2] != wh or pkg.kids is None:
            return False
        pw = w[0]
        pl = "PL" + pw[2:]
        want = [f"unfold acc({pw}({x}), write)", f"fold acc({pl}({wp}), write)", f"fold acc({pw}({wp}), write)",
                f"apply acc({pw}({wp}), write) --* acc({pw}({wh}), write)"]
        return [k.text for k in pkg.kids if k.kids is None] == want and len(pkg.kids) == 4

    def is_link_row(self, s: str, x: str, wp: str) -> bool:
        head = f"assert ({wp} != null) && "
        if not s.startswith(head):
            return False
        links = atoms(s[len(head):], " || ")
        atom = rf"{x} == loc\(member\({wp}, \d+\), 0\)\.v_ptr_\w+"
        return all(re.fullmatch(atom, a) for a in links) and len(set(links)) == len(links)

    def read_step(self, group: list[Node], x: str, n: str) -> dict | None:
        """The step's lines when every one is one of the record's: the rows without the link row and the package, and where the link row stood."""
        wp = self.ghost("p", n)
        step: dict = {"rows": [], "links": [], "packages": [], "head": group[0].idx, "lines": [i for g in group for i in g.lines()]}
        ok = True

        def check(nodes: list[Node]) -> None:
            nonlocal ok
            for k in nodes:
                if k.kids is not None:
                    if not (k.text.startswith("if (") and wp in k.text):
                        ok = False
                        self.bad(k.idx, "a block in a step's nested block that is no guard over the passed node")
                        continue
                    check(k.kids)
                elif not (re.fullmatch(r"fold acc\(PL_\w+\(.+\), write\)", k.text) or (k.text.startswith("assert ") and wp in k.text)):
                    ok = False
                    self.bad(k.idx, "a line of a step's nested block that this tool does not know")

        for g in group:
            for k in g.kids:
                if k.kids is not None and k.text.startswith("package "):
                    step["packages"].append(k)
                    if not self.script_ok(k, x, n):
                        ok = False
                        self.bad(k.idx, "a step's `package` whose head or script is not the record's")
                elif k.kids is not None:
                    if not (k.text.startswith("if (") and wp in k.text):
                        ok = False
                        self.bad(k.idx, "a block in a step that is no row's guard over the passed node")
                        continue
                    step["rows"].append(k)
                    check(k.kids)
                elif self.is_link_row(k.text, x, wp):
                    step["links"].append((len(step["rows"]), k))
                elif k.text.startswith("assert ") and re.search(rf"\b{wp}\b", k.text):
                    step["rows"].append(k)
                else:
                    ok = False
                    self.bad(k.idx, "a line of a step that this tool does not know")
        if len(step["packages"]) != 1:
            ok = False
            self.bad(group[0].idx, f"a step with {len(step['packages'])} `package` blocks, not one")
        return step if ok else None

    # ------------------------------------------------------------------ the give-back
    def giveback(self, node: Node, method: str) -> bool:
        m = re.fullmatch(rf"if \({self.g['r']} && \(perm\(({self.wand})\) > none\)\) \{{", node.text)
        if not m:
            if re.fullmatch(rf"if \(perm\(({self.wand})\) > none\) \{{", node.text):
                self.bad(node.idx, "a give-back whose guard does not ask `w_r`")
            return False
        w = self.wand_of(m.group(2))
        if not w:
            return False
        pw, a, b = w
        ma = re.fullmatch(self.g["c"], a)
        mb = re.fullmatch(self.g["h"], b)
        if not ma or not mb or ma.group(1) != mb.group(1) or ma.group(1) != m.group(1):
            return False
        n = ma.group(1)
        kids = node.kids
        want_tail = [f"fold acc({pw}({a}), write)", f"apply acc({pw}({a}), write) --* acc({pw}({b}), write)", f"unfold acc({pw}({b}), write)"]
        if len(kids) != 6 or self.fod_at(kids, 0, a) != 3 or [k.text if k.kids is None else None for k in kids[3:]] != want_tail:
            self.bad(node.idx, "a give-back whose body is not: the fold on demand with its two rows, `fold`, `apply`, `unfold`")
            return False
        walk = self.walk_of(method, n)
        walk.folds.append(("give-back", kids[0], a))
        walk.gives.append((node, a))
        self.note(method, n, "give-back", node.lines())
        self.take(node.lines())
        for k in kids[1:3]:
            self.check_map(k.idx, "a give-back row", "permission", GIVE_BACK)
        for k in kids[3:]:
            self.check_map(k.idx, "a give-back's line", "internal")
        return True

    # ------------------------------------------------------------------ the sibling lists
    @staticmethod
    def is_loop_body(sibs: list[Node], k: int) -> bool:
        if sibs[k].text != "{":
            return False
        j = k - 1
        while j >= 0 and sibs[j].text.startswith(("invariant ", "decreases ")):
            j -= 1
        return j >= 0 and sibs[j].text.startswith("while (")

    def scan(self, sibs: list[Node], method: str, loops: tuple[int, ...], kind: str) -> None:
        """One sibling list; `loops`: the head lines of the loop bodies it stands in, outermost first; `kind`: "top" (a method's body), "body" (a loop's) or "" (another block)."""
        k = 0
        rl = {"method": method, "loops": loops, "kind": kind, "listrow": None, "listrows": {}, "own": set(), "wand": set(), "wrapper": set(), "k1": {}, "head": sibs[0].idx if sibs else 0}
        self.rowlists.append(rl)
        while k < len(sibs):
            node = sibs[k]
            s = node.text
            if node.kids is not None and self.giveback(node, method):
                k += 1
                continue
            sh = self.step_head(node)
            if sh:
                x, n = sh
                group = [node]
                j = k + 1
                while j < len(sibs) and self.step_head(sibs[j]) == sh:
                    group.append(sibs[j])
                    j += 1
                step = self.read_step(group, x, n)
                if step:
                    w = self.walk_of(method, n)
                    wc = self.ghost("c", n)
                    jump = j < len(sibs) and sibs[j].kids is None and sibs[j].text == f"{wc} := {x}"
                    idxs: list[int] = []
                    if k >= 3 and self.fod_at(sibs, k - 3, x) == 3:
                        w.folds.append(("jump" if jump else "back edge (base)", sibs[k - 3], x))
                        w.rows_of_jumps.append((sibs[k - 2:k], x))
                        if jump:
                            # the fold on demand over X and its two rows stand before the step of a jump
                            for q in sibs[k - 3:k]:
                                idxs += q.lines()
                    else:
                        self.bad(group[0].idx, "a step without the fold on demand over the cursor and its two rows before it")
                    step["jump"] = jump
                    w.steps.append(step)
                    for g in group:
                        idxs += g.lines()
                    if jump:
                        idxs += sibs[j].lines()
                        j += 1
                    w.cursor = w.cursor or x
                    self.note(method, n, "jump-step" if jump else "step", idxs)
                    self.take(idxs)
                k = j
                continue
            if node.kids is not None:
                body = self.is_loop_body(sibs, k)
                if body:
                    self.bodies[node.idx] = node
                self.scan(node.kids, method, loops + (node.idx,) if body else loops, "body" if body else "")
                k += 1
                continue
            m = re.fullmatch(r"var w_(?:[hpc]_(\d+): Ref|r_(\d+): Bool)", s)
            if m:
                n = m.group(1) or m.group(2)
                if m.group(2) and (k == 0 or sibs[k - 1].text != f"var w_c_{n}: Ref"):
                    self.bad(node.idx, "`w_r` that is not declared behind `w_c`")
                self.note(method, n, "ghost " + s[6], node.lines())
                self.take(node.lines())
                k += 1
                continue
            m = re.fullmatch(r"w_(?:[hpc]_(\d+) := null|r_(\d+) := false)", s)
            if m:
                n = m.group(1) or m.group(2)
                self.walk_of(method, n).resets.append((s[2], loops, node.idx))
                if kind == "body" and not all(BEGIN.fullmatch(q.text) or RESET.fullmatch(q.text) for q in sibs[:k]):
                    self.bad(node.idx, "a reset that is not at the top of its loop's body")
                if kind == "":
                    self.bad(node.idx, "a reset inside a block that is no method body and no loop body")
                self.note(method, n, "reset", node.lines())
                self.take(node.lines())
                k += 1
                continue
            m = re.fullmatch(rf"{self.g['h']} := ({IDENT})", s)
            if m and k + 1 < len(sibs):
                n, x = m.group(1), m.group(2)
                flag = sibs[k + 1].text == f"w_r_{n} := true"
                at = k + 2 if flag else k + 1
                if at >= len(sibs):
                    k += 1
                    continue
                nxt = sibs[at]
                w = self.wand_of(nxt.text, "package ") if nxt.kids is None else None
                wh = s.split(" := ")[0]
                if w and w[1] == x and w[2] == wh:
                    wl = self.walk_of(method, n)
                    wl.cursor, wl.pred = x, w[0]
                    if not flag:
                        self.bad(node.idx, "an entry without `w_r := true` right behind it")
                    j = at + 1
                    while j < len(sibs) and sibs[j].text.startswith("label "):
                        j += 1
                    if j >= len(sibs) or not sibs[j].text.startswith("while ("):
                        self.bad(node.idx, "an entry that no loop follows")
                    self.note(method, n, "entry", node.lines() + nxt.lines())
                    self.take(node.lines() + (sibs[k + 1].lines() if flag else []))
                    self.take(nxt.lines(), "internal", "the entry's `package`")
                    k = at + 1
                    continue
            m = re.fullmatch(rf"{self.g['p']} := ({IDENT})", s)
            if m:
                n, x = m.group(1), m.group(2)
                if kind != "body" or k != 0:
                    self.bad(node.idx, "`w_p := cursor` that is not the first statement of a loop's body")
                self.note(method, n, "begin", node.lines())
                self.walk_of(method, n).loops = loops
                self.check_cursor(method, n, x, node.idx)
                self.take(node.lines())
                k += 1
                continue
            m = re.fullmatch(rf"{self.g['c']} := ({IDENT})", s)
            if m:
                n, x = m.group(1), m.group(2)
                j = k - 1
                while j >= 0 and sibs[j].kids is not None and sibs[j].text.startswith("if ("):
                    j -= 1
                if j < 0 or not sibs[j].text.startswith("label l_brk__"):
                    self.bad(node.idx, "`w_c := cursor` that is neither behind a jump's step nor behind a loop's break label")
                self.note(method, n, "exit", node.lines())
                self.check_cursor(method, n, x, node.idx)
                self.take(node.lines())
                k += 1
                continue
            w = self.wand_of(s, "invariant ")
            if w:
                mh = re.fullmatch(self.g["h"], w[2])
                if mh:
                    if k + 1 >= len(sibs) or not (sibs[k + 1].text.startswith("decreases ") or sibs[k + 1].text == "{"):
                        self.bad(node.idx, "a wand invariant that is not the last invariant")
                    self.note(method, mh.group(1), "invariant", node.lines())
                    self.check_cursor(method, mh.group(1), w[1], node.idx)
                    self.take(node.lines(), "internal", "the wand invariant")
                    k += 1
                    continue
            m = re.fullmatch(r"assert forperm a: Ref, b: Ref \[acc\((PW_\w+)\(a\), write\) --\* acc\((PW_\w+)\(b\), write\)\] :: (.*)", s)
            if m and m.group(1) == m.group(2):
                tail = m.group(3)
                mo = re.fullmatch(rf"\(a == ({IDENT})\) && \(b == {self.g['h']}\)", tail)
                if mo:
                    self.note(method, mo.group(2), "wand-row", node.lines())
                    self.take(node.lines(), "leak", "a wand row")
                    rl["own"].add(mo.group(2))
                    k += 1
                    continue
                if tail == "false":
                    self.endrows.append((method, node.idx, "wand :: false"))
                    self.take(node.lines(), "leak", "a wand row")
                    rl["wand"].add(m.group(1))
                    k += 1
                    continue
            m = re.fullmatch(r"assert forperm x: Ref \[(PW_\w+)\(x\)\] :: false", s)
            if m:
                self.endrows.append((method, node.idx, "wrapper"))
                self.take(node.lines(), "leak", "a wrapper row")
                rl["wrapper"].add(m.group(1))
                k += 1
                continue
            mk = re.fullmatch(rf"assert (\(.*\)) ==> \(perm\((PL_\w+)\({self.g['h']}\)\) < write\)", s)
            if mk:
                wh = self.ghost("h", mk.group(3))
                conj = atoms(mk.group(1), " && ")
                ex = [re.fullmatch(rf"{wh} != (.+)", c) for c in conj]
                if all(ex) and not any(re.search(r"\bw_[hpcr]_", e.group(1)) for e in ex):
                    self.note(method, mk.group(3), "k1-row", node.lines())
                    rl["k1"][mk.group(3)] = (mk.group(2), {e.group(1) for e in ex}, node.idx)
                    self.take(node.lines(), "leak", "a K1 row")
                    k += 1
                    continue
            m = re.fullmatch(r"assert forperm x: Ref \[(PL_\w+)\(x\)\] :: (.*)", s)
            if m:
                rl["listrow"] = node.idx
                parts = [] if m.group(2) == "false" else [re.fullmatch(r"x == (.+)", a) for a in atoms(m.group(2), " || ")]
                rl["listrows"][m.group(1)] = ({p.group(1) for p in parts} if all(parts) else None, node.idx)
            k += 1

    def check_cursor(self, method: str, n: str, x: str, idx: int) -> None:
        w = self.walk_of(method, n)
        if w.cursor is None:
            w.cursor = x
        elif w.cursor != x:
            self.bad(idx, f"walk {n}'s cursor is `{w.cursor}`, this line has `{x}`")

    # ------------------------------------------------------------------ top level and the whole checks
    def run(self) -> None:
        method = None  # a method's head stands at the top level before its contract lines and its body block `{`
        for node in parse(self.lines):
            s = node.text
            m = re.fullmatch(r"predicate (PW_\w+)\((\w+): Ref\) \{", s)
            if m and node.kids is not None:
                pl, x = "PL" + m.group(1)[2:], m.group(2)
                want = f"acc({pl}({x}), write) && (({x} != null) ==> acc(lvloc(block_of({x})).lv, write))"
                if len(node.kids) == 1 and node.kids[0].text == want:
                    idxs = node.lines()
                    if idxs[0] > 0 and self.lines[idxs[0] - 1] == "":
                        idxs = [idxs[0] - 1] + idxs
                    self.wrappers.append(m.group(1))
                    self.take(idxs)
                else:
                    self.bad(node.idx, "a wrapper predicate whose body is not the record's")
                continue
            if node.kids is None:
                h = re.match(r"method (\w+)", s)
                if h:
                    method = h.group(1)
                continue
            if s == "{" and method:
                self.scan(node.kids, method, (), "top")
                method = None
            elif not s.startswith("method "):
                method = None
        self.whole()

    def rows_of(self, method: str, n: str, w: "Walk", tag: str) -> None:
        """Record 0077 item 6: the walk's rows at its own back edge, at the back edge of every loop around it, at every end (a list with a list's leak row)."""
        if w.pred is None or not w.loops:
            return
        body, enclosing = w.loops[-1], w.loops[:-1]
        pl = "PL" + w.pred[2:]
        for r in self.rowlists:
            if r["method"] != method:
                continue
            own = r["kind"] == "body" and r["loops"] == w.loops
            back = r["kind"] == "body" and bool(r["loops"]) and r["loops"][-1] in enclosing
            end = not r["loops"] and (r["kind"] == "top" or r["listrow"] is not None)
            at = r["listrow"] if r["listrow"] is not None else r["head"]
            if own:
                if n not in r["own"]:
                    self.bad(at, f"{tag}: the walk's own back edge has no wand row over its cursor")
                if w.pred not in r["wrapper"]:
                    self.bad(at, f"{tag}: the walk's own back edge has no wrapper row")
            if not (end or back):
                continue
            where = "a function's end" if end else "an enclosing loop's back edge"
            if w.pred not in r["wand"]:
                self.bad(at, f"{tag}: no `forperm` over its wand at {where}")
            if w.pred not in r["wrapper"]:
                self.bad(at, f"{tag}: no `forperm` over its wrapper at {where}")
            if (end and not enclosing) or (back and r["loops"][-1] == enclosing[-1]):
                if n not in r["k1"]:
                    self.bad(at, f"{tag}: no K1 row at {where}")
                    continue
                kpl, ex, idx = r["k1"][n]
                row = r["listrows"].get(pl)
                if kpl != pl or row is None:
                    self.bad(idx, f"{tag}: a K1 row over another predicate, or without the list's row beside it")
                elif row[0] != ex:
                    self.bad(idx, f"{tag}: the K1 row's exemption {sorted(ex)} is not the list row's {sorted(row[0]) if row[0] is not None else 'unreadable'}")
                elif idx > row[1]:
                    self.bad(idx, f"{tag}: the K1 row stands behind the list's row")

    def template(self, node: Node, ptr: str) -> tuple[list[tuple[str, int]], int] | None:
        """The step's rows as the fold on demand `node` (over `ptr`) gives them, and where the link row stands: record 0077 item 5's K1 list."""
        kids = node.kids
        if not kids or kids[-1].kids is not None or not re.fullmatch(rf"fold acc\(PL_\w+\({re.escape(ptr)}\), write\)", kids[-1].text):
            return None
        lead = 0
        while lead < len(kids) - 1 and kids[lead].kids is None and kids[lead].text.startswith("assert "):
            lead += 1
        rest = [k for k in kids[lead:-1] if not (k.kids is not None and len(k.kids) == 1 and NULL_FOLD.fullmatch(k.kids[0].text))]
        head, tail = self.flat(kids[:lead], ptr), self.flat(rest, ptr)
        return head + tail + [("assert (@ != null) ==> (perm(lvloc(block_of(@)).lv) == write)", -1)], len(head)

    def whole(self) -> None:
        for (method, n), w in sorted(self.walks.items()):
            tag = f"{method} walk {n}"
            for kind in ("entry", "invariant", "begin", "exit"):
                if w.counts[kind] != 1:
                    self.problems.append(f"{tag}: {w.counts[kind]} of `{kind}`, expected 1")
            if w.counts["step"] + w.counts["jump-step"] == 0:
                self.problems.append(f"{tag}: no step")
            for g in "hpcr":
                if w.counts["ghost " + g] != 1:
                    self.problems.append(f"{tag}: {w.counts['ghost ' + g]} declarations of the ghost w_{g}, expected 1")
                if w.loops:
                    want = sorted(w.loops[:i] for i in range(len(w.loops)))
                    got = sorted(loops for kind, loops, _ in w.resets if kind == g)
                    if got != want:
                        self.problems.append(f"{tag}: resets of w_{g} at loop depths {[len(x) for x in got]}, expected one at the method's start and one at the top of each loop around the walk ({[len(x) for x in want]})")
            if w.counts["give-back"] == 0:
                self.problems.append(f"{tag}: no give-back")
            if w.counts["step"] and not w.counts["wand-row"]:
                self.problems.append(f"{tag}: a back-edge step and no wand row")
            self.rows_of(method, n, w, tag)
            if not w.folds:
                continue
            base_kind, base, bptr = next((f for f in w.folds if f[0] == "back edge (base)"), w.folds[0])
            base_flat = self.flat([base], bptr)
            for kind, node, ptr in w.folds:
                got = self.flat([node], ptr)
                if [t for t, _ in got] != [t for t, _ in base_flat]:
                    self.problems.append(f"{tag}: line {node.idx + 1}: the {kind} fold on demand is not the {base_kind} one (line {base.idx + 1}) but for the pointer: {first_difference(base_flat, got)}")
                    continue
                # a jump's fold keeps the back edge's categories, a give-back's rows are `permission`
                for (text, fidx), (_, idx) in zip(base_flat, got):
                    if self.rows is None or not text.startswith("assert "):
                        continue
                    if kind == "give-back":
                        self.check_map(idx, "a give-back row", "permission", GIVE_BACK)
                    elif [r[1] for r in self.entries(idx)] != [r[1] for r in self.entries(fidx)]:
                        self.bad(idx, "a row of a jump's fold on demand whose category is not the back edge's")
            tmpl = self.template(base, bptr)
            if tmpl is None:
                self.problems.append(f"{tag}: line {base.idx + 1}: a fold on demand whose last statement is not the fold over the cursor")
                continue
            want, link_at = tmpl
            links = self.links_of(tag, w)
            for step in w.steps:
                self.check_step(tag, w, step, want, link_at, links)

    def links_of(self, tag: str, w: "Walk") -> set[str] | None:
        """The links the walk's body passes: every assignment `X := t` in it, `t` followed through `t := u` to `loc(member(X, i), 0).v_ptr_...` (record 0077 item 1: `v = v->m`, or `v = x` with `x = v->m`)."""
        if not w.loops or w.cursor is None:
            return None
        assigned: dict[str, set[str]] = collections.defaultdict(set)
        for i in self.bodies[w.loops[-1]].lines():
            m = re.fullmatch(rf"({IDENT}) := (.+)", self.lines[i].strip())
            if m and not re.fullmatch(r"w_[hpcr]_\d+", m.group(1)):
                assigned[m.group(1)].add(m.group(2))
        link = re.compile(rf"loc\(member\({w.cursor}, \d+\), 0\)\.v_ptr_\w+")
        found: set[str] = set()
        seen: set[str] = set()
        todo = list(assigned.get(w.cursor, set()))
        while todo:
            r = todo.pop()
            if link.fullmatch(r):
                found.add(r)
            elif r in assigned:
                if r not in seen:
                    seen.add(r)
                    todo += assigned[r]
            else:
                self.problems.append(f"{tag}: an assignment of the cursor that leads to no link of it: `{r[:120]}`")
        if not found:
            self.problems.append(f"{tag}: no assignment of the cursor by a link in the walk's body")
        return found

    def check_step(self, tag: str, w: "Walk", step: dict, want: list[tuple[str, int]], link_at: int, links: set[str] | None) -> None:
        wp = self.ghost("p", w.n)
        head = step["head"]
        got = self.flat(step["rows"], wp)
        if len(step["links"]) != 1:
            self.bad(head, f"{tag}: a step with {len(step['links'])} link rows, not one (the link row `assert ({wp} != null) && (cursor == link)` is what makes the wand sound)")
        else:
            pos, row = step["links"][0]
            at = len(self.flat(step["rows"][:pos], wp))
            if at != link_at:
                self.bad(row.idx, f"{tag}: the link row does not stand between the block rows and the nested blocks (at row {at}, expected {link_at})")
            self.check_map(row.idx, "the link row", "leak", ONE_NODE)
            named = {a.split(" == ", 1)[1].replace(f"member({wp},", f"member({w.cursor},") for a in atoms(row.text[len(f"assert ({wp} != null) && "):], " || ")}
            if links is not None and named != links:
                self.bad(row.idx, f"{tag}: the link row names {len(named)} link(s), the body's assignments pass {len(links)}")
        if [t for t, _ in got] != [t for t, _ in want]:
            self.problems.append(f"{tag}: line {head + 1}: the step's rows are not the fold's rows: {first_difference(want, got)}")
            return
        for (text, _), (_, idx) in zip(want, got):
            if text.startswith("assert "):
                self.check_map(idx, "a step row", "leak", PASSED)
            elif text.startswith("fold "):
                self.check_map(idx, "a step's `fold`", "internal")
        for i in step["packages"][0].lines():
            self.check_map(i, "a step's script line", "internal")
        # record 0077 item 5: the rows of a step have one position
        positions = {(r[2], r[3], r[4]) for i in step["lines"] for r in self.entries(i)}
        if len(positions) > 1:
            self.bad(head, f"{tag}: a step whose rows have {len(positions)} positions")


def first_difference(a: list[tuple[str, int]], b: list[tuple[str, int]]) -> str:
    for i, ((x, _), (y, _)) in enumerate(zip(a, b)):
        if x != y:
            return f"row {i}: `{x[:100]}` against `{y[:100]}`"
    return f"{len(a)} lines against {len(b)}"


def invert(base: Path, new: Path) -> tuple[list[str], list[str]]:
    """(what was removed, the problems) of one pair of files."""
    old_lines = base.read_text().split("\n")
    new_lines = new.read_text().split("\n")
    bm, nm = Path(str(base) + ".map"), Path(str(new) + ".map")
    if bm.exists() != nm.exists():
        return [], [f"one side has a map and the other has not"]
    new_rows = read_map(nm) if nm.exists() else None
    old_rows = read_map(bm) if bm.exists() else None
    inv = Inverse(new_lines, new_rows)
    try:
        inv.run()
    except ValueError as e:
        return [], [str(e)]
    problems = list(inv.problems)
    kept = [i for i in range(len(new_lines)) if i not in inv.drop]
    out = [new_lines[i] for i in kept]
    moved: list[str] = []
    for j, line in enumerate(out):
        if not line.startswith("//"):
            break
        m = EXPECT.fullmatch(line)
        mb = EXPECT.fullmatch(old_lines[j]) if j < len(old_lines) else None
        if not m or not mb or m.group(1) != mb.group(1):
            continue
        at = int(m.group(2)) - 1
        if at in kept:
            out[j] = f"{m.group(1)}{kept.index(at) + 1}"
        elif new_rows is not None and new_lines[at].strip().startswith("assert ") and [r[1] for r in new_rows.get(at + 1, [])] == ["leak"]:
            out[j] = old_lines[j]
            moved.append(f"the expected failure moved from base L{mb.group(2)} to the walk's `leak` row, new L{at + 1}: {new_lines[at].strip()[:100]}")
    if out != old_lines:
        k = next((k for k, (x, y) in enumerate(zip(out, old_lines)) if x != y), min(len(out), len(old_lines)))
        problems.append(f"the Viper differs beyond the walk's lines at base line {k + 1} (new line {kept[k] + 1 if k < len(kept) else '-'}; {len(out)} lines after the inverse, {len(old_lines)} in the base): "
                        f"new `{out[k].strip()[:160] if k < len(out) else '<end>'}` base `{old_lines[k].strip()[:160] if k < len(old_lines) else '<end>'}`")
    if old_rows is not None:
        renumbered = {n + 1: new_rows[i + 1] for n, i in enumerate(kept) if i + 1 in new_rows}
        if renumbered != old_rows:
            keys = sorted(set(renumbered) | set(old_rows))
            k = next(k for k in keys if renumbered.get(k) != old_rows.get(k))
            problems.append(f"the map differs at base line {k}: new {renumbered.get(k)} base {old_rows.get(k)}")
    what: list[str] = list(moved)
    if inv.wrappers:
        what.append("wrappers " + ",".join(inv.wrappers))
    for (method, n), w in sorted(inv.walks.items()):
        parts = [f"{kind} {c} @{'/'.join(dict.fromkeys(w.where[kind]))}" for kind, c in sorted(w.counts.items()) if not kind.startswith("ghost")]
        what.append(f"{method} walk {n} cursor {w.cursor}: " + ", ".join(parts))
    by_method = collections.Counter((m, t) for m, _, t in inv.endrows)
    for (m, t), c in sorted(by_method.items()):
        what.append(f"{m}: {c} row(s) {t}")
    if not inv.drop:
        problems.append("differs, and nothing in it is a kept walk's line")
    return what, problems


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__.split("\n")[0], file=sys.stderr)
        return 2
    base, new = Path(argv[1]), Path(argv[2])
    if base.is_file() != new.is_file():
        print("two files or two directories", file=sys.stderr)
        return 2
    pairs: list[tuple[str, Path, Path]] = []
    only_base: list[str] = []
    only_new: list[str] = []
    if base.is_file():
        pairs.append((new.name, base, new))
    else:
        bt = {str(p.relative_to(base)) for p in base.rglob("*.vpr")}
        nt = {str(p.relative_to(new)) for p in new.rglob("*.vpr")}
        if not bt or not nt:
            print("no .vpr file in one of the trees", file=sys.stderr)
            return 2
        only_base, only_new = sorted(bt - nt), sorted(nt - bt)
        pairs = [(r, base / r, new / r) for r in sorted(bt & nt)]
    changed: list[str] = []
    failed = 0
    for rel, b, n in pairs:
        bm, nm = Path(str(b) + ".map"), Path(str(n) + ".map")
        if b.read_bytes() == n.read_bytes() and (bm.exists() == nm.exists()) and (not bm.exists() or norm(bm.read_text()) == norm(nm.read_text())):
            continue
        what, problems = invert(b, n)
        changed.append(rel)
        print(f"{rel}: " + ("explained" if not problems else "NOT explained"))
        for w in what:
            print("    " + w)
        for p in problems[:12]:
            print("    PROBLEM " + p)
        if len(problems) > 12:
            print(f"    ... and {len(problems) - 12} more")
        failed += bool(problems)
    programs = sorted({re.sub(r"\.(c23|c17|c11|c\+\+20)\.vpr$", "", r) for r in changed})
    print(f"compared {len(pairs)} .vpr files; changed: {len(changed)} files of {len(programs)} programs; NOT explained: {failed}")
    for p in programs:
        print("  ", p)
    for label, only in (("only in base", only_base), ("only in new", only_new)):
        print(f"{label}: {len(only)}")
        for x in only[:50]:
            print("  ", x)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
