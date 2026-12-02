#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Mutation battery for the Viper lint (decision 0064 item 17; method item 5 of
.claude/plans/m4-5e1e2f-arrays-of-structures.md).

    lint_mutate.py --new <lint dir|lint_viper.py> [--base <lint dir|lint_viper.py>] [--classes a,b] [--scope trusted|contracts]
                   [--expect-refused a,b] [--max-per-class N] [--seed S] [--jobs N] [--out FILE] [--show N]
                   <dir | .vpr file>...

Every `.vpr` that the NEW lint judges clean is mutated IN MEMORY (nothing is written), one mutant at a time, and each mutant is judged
by the NEW lint (and by the BASE lint when one is given).  A mutant that lints clean is a trusted clause, a row or a witness the lint does
not judge.  The mutants live in the requires/ensures rows of the bodiless (trusted) methods (`--scope trusted`, the default; the
trusted methods carry no check of their own, so only the lint stands there) or of every method (`--scope contracts`).  Classes:

  ensures-false        an `ensures` row replaced by `ensures false`
  row-dropped          a row replaced by a comment line (its map entries dropped, the numbering kept)
  row-doubled          a row stated twice (the copy takes the row's map entries; the later lines shift)
  count-restated       the counts of one receiver's rows of one method, all of them, restated at ANOTHER count that the unit's structure
                       allocations declare (question 405's shape: a group stated wholly at another type's count; the allocations are
                       the tables' source and are not mutated)
  clause-regrouped     `Q :: {T} (X && Y) ==> C` as `Q :: {T} X && (Y ==> C)` (R1), `A ==> (B && C)` as `(A ==> B) && C` (R3)
  clause-regrouped-equiv   an equivalent regrouping `(A && B) && C` as `A && (B && C)` (R4): a CONTROL, never counted as a hole
  witness-entry-renamed    an entry `<ref>=<type>` of the head line's `// cerastes:struct-types` comment given ANOTHER structure type
                           that the file's allocations declare, the rows left alone
  witness-type-bogus       an entry given a type no allocation of the file declares
  witness-ref-bogus        an entry for a name the head does not declare
  witness-entry-dropped    one entry of a comment that holds two or more removed
  witness-entry-doubled    an entry stated twice (a root named twice)
  witness-comment-dropped  the whole comment removed (with one entry, it is also what dropping the entry gives)
  loaded-restated          ONE row that loads a pointer (`<term>.v_ptr_struct_<T>` outside `acc(...)`) or names a ghost `hv_` formal, its counts restated at ANOTHER count the
                           unit's allocations declare, the other rows of its group left alone (question 433: a length fact on such a row is read at the counts of the type its
                           field names, by the per-fact reader; the combine of runs has no loaded-type clause since audit round LW2: a clean mutant that the previous lint refused is a regression)
  witness-added-head       a witness comment added to the head of a method the lowering writes none on (an `alloc_*`, `zero_arr_*`, `copy_arr_*` ... method that is not built from a C
                           function's parameters), one entry per `Ref` formal or result and declared type
  witness-added-formal     an entry added for a `Ref` formal or result of an `f_` method or of `program_start` that has none (a pointer to a scalar, a pointer to a pointer: the lowering
                           writes no entry for it).  Informational: the lint cannot know the C type, so such an entry is admitted where its group reads no table; it adds a restriction at most

With --base, a mutant clean under NEW and refused under BASE on a file that both lints judge clean is a REGRESSION: the NEW lint lets a
mutant pass that the previous lint refused.  --expect-refused lists the classes of the rule under test: a clean mutant of one is a
failure.  Exit status: 0 when there is no regression and no clean mutant of an expected class, 1 otherwise, 2 for usage.  The job count
is --jobs, else CERASTES_JOBS, else 1.
"""

import argparse
import collections
import multiprocessing
import random
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lintcmp  # noqa: E402

# the witness comment: the head line of a method ends in `// cerastes:struct-types <ref>=<type> ...` (decision 0064 item 17); one constant
WITNESS_RE = re.compile(r"cerastes:struct-types((?:[ \t]+[^\s=/]+=[^\s=/]+)*)")
ALLOC_STRUCT_RE = re.compile(r"^method alloc_(struct_[0-9]+_[A-Za-z0-9_]+)\(")
METHOD_RE = re.compile(r"^method ([^\s(]+)\(")
CLAUSE_RE = re.compile(r"^(\s*)(requires|ensures) (.*)$")
KEYWORDS = ("requires", "ensures", "decreases")
CLASSES = ("ensures-false", "row-dropped", "row-doubled", "count-restated", "clause-regrouped", "clause-regrouped-equiv",
           "witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled",
           "witness-comment-dropped", "loaded-restated", "witness-added-head", "witness-added-formal")
CONTROLS = frozenset({"clause-regrouped-equiv"})
DROPPED = "  // dropped by lint_mutate"
# the families of trusted methods the audits reported by (a method's kind is its name's longest matching prefix)
KINDS = ("alloc_arr_struct", "zero_arr_struct", "alloc_arr_row", "alloc_arr_mat", "zero_arr_row", "zero_arr_mat", "alloc_arr_", "zero_arr_", "copy_arr_",
         "alloc_struct_", "alloc_", "program_start", "f_", "pf_")


def kind_of(method: str) -> str:
    for k in KINDS:
        if method.startswith(k):
            return k
    return "other"


@dataclass
class Method:
    name: str
    line: int  # 1-based head line
    rows: list[int] = field(default_factory=list)  # requires/ensures lines
    has_body: bool = False


@dataclass
class Mutant:
    cls: str
    line: int  # the line the mutation is about (1-based)
    desc: str
    edits: dict[int, str] = field(default_factory=dict)  # line -> new text
    drops: set[int] = field(default_factory=set)
    double_after: int = 0  # a line to state twice (0: none)


def methods_of(lines: list[str]) -> list[Method]:
    """The methods of a Viper text and their requires/ensures rows (every clause is one line in the emitted text)."""
    out: list[Method] = []
    i = 0
    while i < len(lines):
        m = METHOD_RE.match(lines[i])
        if m is None:
            i += 1
            continue
        meth = Method(m.group(1), i + 1)
        j = i + 1
        # a tag line (`// cerastes:owning-global ...`) may stand between the head and the clauses: it ends nothing
        while j < len(lines) and (lines[j].strip().split(" ", 1)[0] in KEYWORDS or lines[j].strip().startswith("//")):
            if lines[j].strip().startswith(("requires ", "ensures ")):
                meth.rows.append(j + 1)
            j += 1
        meth.has_body = j < len(lines) and lines[j].strip().startswith("{")
        out.append(meth)
        i = j
    return out


def row_coverage(lines: list[str]) -> tuple[int, int]:
    """(the requires/ensures rows the file holds, the rows `methods_of` attributes to a method): a difference is a method head or a clause shape the battery does not read, never silently."""
    present = sum(1 for line in lines if line.strip().startswith(("requires ", "ensures ")) and CLAUSE_RE.match(line))
    return present, sum(len(m.rows) for m in methods_of(lines))


def struct_types(lines: list[str]) -> list[str]:
    """The structure types the file's allocations declare (`alloc_struct_<id>_<tag>` declares `struct_<id>_<tag>`), in order."""
    return [m.group(1) for line in lines if (m := ALLOC_STRUCT_RE.match(line))]


_COUNT_BOUND = re.compile(r"(\(\w+ < )(\d+)(\))")
_LEN_OPEN = re.compile(r"(?<![\w$'.])len\(")
_EQ_COUNT = re.compile(r"\s*==\s*(\d+)(?![\w$'.])")


def count_positions(text: str) -> list[tuple[int, int, int]]:
    """(start, end, value) of every count in `text`: the bound of a quantified index `(j < 5)` and the length `len(...) == 5` (the parenthesis of `len(` is matched, so that
    `len(a) ... offset_of(b) == 0` never reads the offset as a length)."""
    spans = [(m.start(2), m.end(2), int(m.group(2))) for m in _COUNT_BOUND.finditer(text)]
    for m in _LEN_OPEN.finditer(text):
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += (text[j] == "(") - (text[j] == ")")
            j += 1
        if depth == 0 and (e := _EQ_COUNT.match(text, j)):
            spans.append((e.start(1), e.end(1), int(e.group(1))))
    return sorted(set(spans))


def restate(text: str, old: int, new: int) -> str:
    out = text
    for start, end, value in reversed(count_positions(text)):
        if value == old:
            out = out[:start] + str(new) + out[end:]
    return out


_RECEIVER_RE = re.compile(r"(GB_[\w$']+)\(\)|(?:block_of|member|offset_of|lvloc)\(([\w$']+)")


def receiver_of(row: str) -> str:
    """A cheap receiver of a row (the first global or the first variable under `block_of`/`member`/`offset_of`/`lvloc`): the grouping key of count-restated."""
    m = _RECEIVER_RE.search(row)
    if m is None:
        return ""
    return m.group(1) or m.group(2)


def top_split(s: str, op: str) -> int:
    """Index of the LAST top-level occurrence of ` op ` in s, or -1."""
    depth = 0
    last = -1
    for i, c in enumerate(s):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and s.startswith(f" {op} ", i):
            last = i
    return last


def strip1(s: str) -> str | None:
    s = s.strip()
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0 and i != len(s) - 1:
                    return None
        return s[1:-1]
    return None


_QUANT_RE = re.compile(r"^(forall [^:]*(?:: Int, \w+)*: Int :: \{ [^{}]* \} )(.*)$")


def regroupings(clause: str) -> list[tuple[str, str]]:
    """The regroupings of one clause (the tokens and their order never change): R1, R3 and the equivalent control R4."""
    out: list[tuple[str, str]] = []
    m = _QUANT_RE.match(clause)
    if m:
        head, rest = m.groups()
        i = top_split(rest, "==>")
        if i >= 0:
            ante, cons = rest[:i], rest[i + 5:]
            a = strip1(ante)
            if a is not None:
                j = top_split(a, "&&")
                if j >= 0:
                    out.append(("R1", f"{head}{a[:j]} && ({a[j + 4:]} ==> {cons})"))
            c = strip1(cons)
            if c is not None:
                j = top_split(c, "&&")
                if j >= 0:
                    out.append(("R3", f"{head}({ante} ==> {c[:j]}) && {c[j + 4:]}"))
    else:
        j = top_split(clause, "&&")
        if j >= 0:
            left = strip1(clause[:j])
            if left is not None:
                k = top_split(left, "&&")
                if k >= 0:
                    out.append(("R4", f"{left[:k]} && ({left[k + 4:]} && {clause[j + 4:]})"))
    return out


def strip_acc(text: str) -> str:
    """`text` without its `acc(...)` calls (balanced): the cell argument of a permission names a field and loads nothing."""
    out, i = [], 0
    while i < len(text):
        m = re.compile(r"(?<![\w$'.])acc\(").search(text, i)
        if m is None:
            out.append(text[i:])
            break
        out.append(text[i:m.start()])
        depth, j = 1, m.end()
        while j < len(text) and depth:
            depth += (text[j] == "(") - (text[j] == ")")
            j += 1
        i = j
    return "".join(out)


def loads_pointer(row: str) -> bool:
    """A row that loads a pointer from a field (`<term>.v_ptr_struct_<T>` outside an `acc(...)`) or names a ghost formal `hv_...` (the value of a loaded pointer)."""
    code = strip_acc(row.split("//", 1)[0])
    return ".v_ptr_struct_" in code or re.search(r"(?<![\w$'.])hv_", code) is not None


REF_FORMAL_RE = re.compile(r"([\w$']+): Ref")
GB_DECL_RE = re.compile(r"^\s*unique\s+function\s+(GB_[\w$']+)\(\)\s*:\s*Block\s*$")


def with_entry(line: str, entry: str) -> str:
    """The head line `line` with `entry` added to its witness comment (a comment made if it has none)."""
    w = witness_of(line)
    if w is not None:
        before, entries, after = w
        return rebuild(before, [*entries, entry], after)
    return line + (" " if "//" in line else " // ") + "cerastes:struct-types " + entry


def witness_of(line: str):
    """(before, entries, after) of a head line with a witness comment, `before`/`after` the text around the whole `cerastes:struct-types ...` token; None if the line has none."""
    if "//" not in line:
        return None
    cut = line.index("//")
    m = WITNESS_RE.search(line, cut)
    if m is None:
        return None
    entries = m.group(1).split()
    return line[:m.start()], entries, line[m.end():]


def rebuild(before: str, entries: list[str], after: str) -> str:
    if entries:
        return before + "cerastes:struct-types " + " ".join(entries) + after
    text = before + after
    if re.search(r"//[ \t]*$", text):
        return re.sub(r"[ \t]*//[ \t]*$", "", text)
    return text


def generate(lines: list[str], classes: frozenset[str], scope: str) -> list[Mutant]:
    """Every mutant of the requested classes of one file, in a deterministic order."""
    meths = methods_of(lines)
    types = struct_types(lines)
    out: list[Mutant] = []
    in_scope = [m for m in meths if scope == "contracts" or not m.has_body]
    for meth in in_scope:
        for n in meth.rows:
            text = lines[n - 1]
            cm = CLAUSE_RE.match(text)
            if cm is None:
                continue
            ind, kw, body = cm.groups()
            if "ensures-false" in classes and kw == "ensures" and body.strip() != "false":
                out.append(Mutant("ensures-false", n, f"{meth.name}: `ensures false` for the row", {n: f"{ind}ensures false"}))
            if "row-dropped" in classes:
                out.append(Mutant("row-dropped", n, f"{meth.name}: the row dropped", drops={n}))
            if "row-doubled" in classes:
                out.append(Mutant("row-doubled", n, f"{meth.name}: the row stated twice", double_after=n))
            if classes & {"clause-regrouped", "clause-regrouped-equiv"}:
                for tag, new in regroupings(body):
                    cls = "clause-regrouped-equiv" if tag == "R4" else "clause-regrouped"
                    if cls in classes:
                        out.append(Mutant(cls, n, f"{meth.name}: {tag} regrouping", {n: f"{ind}{kw} {new}"}))
    if "count-restated" in classes:
        unit = sorted({v for m in meths if m.name.startswith("alloc_struct_") for n in m.rows for _s, _e, v in count_positions(lines[n - 1])})
        for meth in in_scope:
            if meth.name.startswith("alloc_struct_"):
                continue
            groups: dict[str, list[int]] = {}
            for n in meth.rows:
                groups.setdefault(receiver_of(lines[n - 1]), []).append(n)
            for recv, rows in groups.items():
                own = sorted({v for n in rows for _s, _e, v in count_positions(lines[n - 1])})
                for old in own:
                    for new in unit:
                        if new == old:
                            continue
                        edits = {n: restate(lines[n - 1], old, new) for n in rows}
                        edits = {n: t for n, t in edits.items() if t != lines[n - 1]}
                        if edits:
                            out.append(Mutant("count-restated", min(edits), f"{meth.name} [{recv or '-'}]: counts {old} restated as {new} in {len(edits)} rows", edits))
    if "loaded-restated" in classes:
        unit = sorted({v for m in meths if m.name.startswith("alloc_struct_") for n in m.rows for _s, _e, v in count_positions(lines[n - 1])})
        for meth in in_scope:
            for n in meth.rows:
                text = lines[n - 1]
                if not loads_pointer(text):
                    continue
                for old_count in sorted({v for _s, _e, v in count_positions(text)}):
                    for new_count in unit:
                        if new_count != old_count:
                            out.append(Mutant("loaded-restated", n, f"{meth.name}: a row that loads a pointer, counts {old_count} restated as {new_count}", {n: restate(text, old_count, new_count)}))
    if classes & {"witness-added-head", "witness-added-formal"}:
        for meth in meths:
            head = lines[meth.line - 1]
            names = REF_FORMAL_RE.findall(head.split("//", 1)[0])
            if meth.name == "program_start":
                names = [m.group(1) for line in lines if (m := GB_DECL_RE.match(line))]
            if not names:
                continue
            w = witness_of(head)
            have = {e.partition("=")[0] for e in w[1]} if w else set()
            c_built = meth.name.startswith("f_") or meth.name == "program_start"
            cls = "witness-added-formal" if c_built else "witness-added-head"
            if cls not in classes:
                continue
            for ref in names:
                if ref in have:
                    continue
                for typ in types:
                    what = "has no entry for" if c_built else "should carry no witness: entry for"
                    out.append(Mutant(cls, meth.line, f"{meth.name}: the head {what} `{ref}`, given {typ}", {meth.line: with_entry(head, f"{ref}={typ}")}))
    witness_classes = classes & {"witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled", "witness-comment-dropped"}
    if witness_classes:
        for meth in meths:
            w = witness_of(lines[meth.line - 1])
            if w is None:
                continue
            before, entries, after = w
            n = meth.line
            if "witness-comment-dropped" in classes:
                out.append(Mutant("witness-comment-dropped", n, f"{meth.name}: the whole witness comment dropped", {n: rebuild(before, [], after)}))
            for k, entry in enumerate(entries):
                ref, _, typ = entry.partition("=")
                if "witness-entry-renamed" in classes:
                    for other in types:
                        if other != typ:
                            new = entries[:k] + [f"{ref}={other}"] + entries[k + 1:]
                            out.append(Mutant("witness-entry-renamed", n, f"{meth.name}: `{ref}` renamed from {typ} to {other}", {n: rebuild(before, new, after)}))
                if "witness-type-bogus" in classes:
                    new = entries[:k] + [f"{ref}=struct_999_Nowhere"] + entries[k + 1:]
                    out.append(Mutant("witness-type-bogus", n, f"{meth.name}: `{ref}` given a type no allocation declares", {n: rebuild(before, new, after)}))
                if "witness-ref-bogus" in classes:
                    new = entries[:k] + [f"{ref}_nowhere={typ}"] + entries[k + 1:]
                    out.append(Mutant("witness-ref-bogus", n, f"{meth.name}: entry for `{ref}_nowhere`, which the head does not declare", {n: rebuild(before, new, after)}))
                if "witness-entry-dropped" in classes and len(entries) >= 2:
                    new = entries[:k] + entries[k + 1:]
                    out.append(Mutant("witness-entry-dropped", n, f"{meth.name}: the entry for `{ref}` dropped", {n: rebuild(before, new, after)}))
                if "witness-entry-doubled" in classes:
                    new = entries[:k + 1] + [entry] + entries[k + 1:]
                    out.append(Mutant("witness-entry-doubled", n, f"{meth.name}: the entry for `{ref}` stated twice", {n: rebuild(before, new, after)}))
    return out


def apply(lines: list[str], map_text: str | None, mut: Mutant) -> tuple[str, str | None]:
    """The text and the map of the mutant (the numbering of unmutated lines kept, but after a doubled row, which shifts the later lines and the map with them)."""
    new = list(lines)
    for n, t in mut.edits.items():
        new[n - 1] = t
    for n in mut.drops:
        new[n - 1] = DROPPED
    entries = [e for e in map_text.split("\n") if e.strip()] if map_text is not None else None
    if entries is not None and mut.drops:
        entries = [e for e in entries if not (re.match(r"\d+", e) and int(re.match(r"\d+", e).group()) in mut.drops)]
    if mut.double_after:
        a = mut.double_after
        new.insert(a, new[a - 1])
        if entries is not None:
            shifted: list[str] = []
            for e in entries:
                f = e.split("\t")
                if f[0].isdigit():
                    n = int(f[0])
                    shifted.append("\t".join([str(n + 1 if n > a else n), *f[1:]]))
                    if n == a:
                        shifted.append("\t".join([str(a + 1), *f[1:]]))
                else:
                    shifted.append(e)
            entries = shifted
    return "\n".join(new), ("\n".join(entries) + "\n" if entries is not None else None)


_LOADED: dict[str, object] = {}


def _init_worker(new_spec: str, base_spec: str | None) -> None:
    _LOADED["new"] = lintcmp.load_lint(new_spec, "new")
    _LOADED["base"] = lintcmp.load_lint(base_spec, "base") if base_spec else None


def problem_line(p: str) -> int:
    m = re.match(r".*?:([0-9]+): ", p)
    return int(m.group(1)) if m else 0


def judge_file(job: tuple[str, frozenset[str], str, int, int]):
    """Every mutant of one file: the file's own verdicts and a record per mutant."""
    path, classes, scope, cap, seed = job
    text, map_text = lintcmp.read_pair(path)
    lines = text.split("\n")
    new_lint, base_lint = _LOADED["new"], _LOADED["base"]
    own_new = lintcmp.lint_text(new_lint, text, map_text, "F")
    own_base = lintcmp.lint_text(base_lint, text, map_text, "F") if base_lint else None
    if own_new:
        return path, False, None, []
    muts = generate(lines, classes, scope)
    if cap:
        by_class: dict[str, list[Mutant]] = {}
        for m in muts:
            by_class.setdefault(m.cls, []).append(m)
        muts = []
        for cls in sorted(by_class):
            group = by_class[cls]
            if len(group) > cap:
                group = sorted(random.Random(f"{seed}:{path}:{cls}").sample(group, cap), key=lambda m: (m.line, m.desc))
            muts += group
    records = []
    for m in muts:
        mt, mm = apply(lines, map_text, m)
        pn = lintcmp.lint_text(new_lint, mt, mm, "F")
        pb = lintcmp.lint_text(base_lint, mt, mm, "F") if base_lint else None
        records.append({"cls": m.cls, "kind": kind_of(m.desc.split(":", 1)[0].split(" [", 1)[0]), "line": m.line, "desc": m.desc, "new_clean": not pn, "at_line": any(problem_line(p) in (m.line, *m.edits, *m.drops) for p in pn),
                        "base_clean": (not pb) if pb is not None else None, "first": pn[0][:200] if pn else ""})
    return path, True, (own_base == [] if own_base is not None else None), records


def collect(paths: list[str]) -> list[str]:
    files: list[str] = []
    for p in paths:
        pp = Path(p)
        files += [str(pp)] if pp.is_file() else sorted(str(x) for x in pp.rglob("*.vpr") if not x.name.startswith("._"))
    return files


by_kind: dict[tuple[str, str], collections.Counter] = {}


def summarize(results, expect: frozenset[str]):
    """The per-class table and the failures: regressions (new clean, base refused, base also clean on the unmutated file) and clean mutants of expected classes."""
    table: dict[str, collections.Counter] = {}
    by_kind.clear()
    regressions: list[tuple[str, dict]] = []
    expected_clean: list[tuple[str, dict]] = []
    for path, judged, base_ok, records in results:
        if not judged:
            continue
        for r in records:
            t = table.setdefault(r["cls"], collections.Counter())
            t["mutants"] += 1
            t["new_clean"] += r["new_clean"]
            k = by_kind.setdefault((r["cls"], r["kind"]), collections.Counter())
            k["mutants"] += 1
            k["new_clean"] += r["new_clean"]
            t["refused_at_line"] += (not r["new_clean"]) and r["at_line"]
            if r["base_clean"] is not None:
                t["base_clean"] += r["base_clean"]
            if r["cls"] in CONTROLS:
                continue
            if r["new_clean"] and r["base_clean"] is False and base_ok:
                t["regressions"] += 1
                regressions.append((path, r))
            if r["new_clean"] and r["cls"] in expect:
                expected_clean.append((path, r))
    return table, regressions, expected_clean


def run(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--new", required=True)
    parser.add_argument("--base")
    parser.add_argument("--classes", default=",".join(CLASSES))
    parser.add_argument("--scope", choices=("trusted", "contracts"), default="trusted")
    parser.add_argument("--expect-refused", default="")
    parser.add_argument("--max-per-class", type=int, default=0, help="per file and class: a deterministic sample of this many mutants (0: all)")
    parser.add_argument("--seed", default="0")
    parser.add_argument("--jobs", type=int)
    parser.add_argument("--out")
    parser.add_argument("--show", type=int, default=5)
    parser.add_argument("--by-kind", action="store_true", help="also a row per (class, kind of method), the way the audits reported")
    parser.add_argument("paths", nargs="+")
    args = parser.parse_args(argv)
    classes = frozenset(c for c in args.classes.split(",") if c)
    expect = frozenset(c for c in args.expect_refused.split(",") if c)
    unknown = (classes | expect) - set(CLASSES)
    if unknown:
        print(f"lint_mutate: unknown classes {sorted(unknown)}", file=sys.stderr)
        return 2
    try:
        lintcmp.lint_path(args.new)
        if args.base:
            lintcmp.lint_path(args.base)
    except FileNotFoundError as err:
        print(f"lint_mutate: {err}", file=sys.stderr)
        return 2
    files = collect(args.paths)
    jobs = lintcmp.job_count(args.jobs)
    work = [(f, classes, args.scope, args.max_per_class, args.seed) for f in files]
    if jobs > 1 and len(work) > 1:
        with multiprocessing.Pool(jobs, _init_worker, (args.new, args.base)) as pool:
            results = pool.map(judge_file, work, chunksize=1)
    else:
        _init_worker(args.new, args.base)
        results = [judge_file(w) for w in work]
    table, regressions, expected_clean = summarize(results, expect)
    judged = sum(1 for r in results if r[1])
    present = attributed = 0
    for f in files:
        a, b = row_coverage(Path(f).read_text(errors="replace").split("\n"))
        present += a
        attributed += b
    print(f"lint_mutate: rows present {present}, attributed to a method {attributed}" + ("" if present == attributed else f"  ** {present - attributed} ROWS NOT READ: the battery misses them **"))
    print(f"lint_mutate: {len(files)} files, {judged} clean under the NEW lint (the rest are not mutated), scope {args.scope}")
    print(f"{'class':28}{'mutants':>9}{'clean(new)':>12}{'refused@line':>14}" + (f"{'clean(base)':>13}{'REGRESSIONS':>13}" if args.base else ""))
    for cls in CLASSES:
        if cls not in table:
            continue
        t = table[cls]
        row = f"{cls:28}{t['mutants']:>9}{t['new_clean']:>12}{t['refused_at_line']:>14}"
        if args.base:
            row += f"{t['base_clean']:>13}{t['regressions']:>13}"
        print(row + ("   (control)" if cls in CONTROLS else ""))
    if args.by_kind:
        print(f"{'class':28}{'method kind':20}{'mutants':>9}{'clean(new)':>12}")
        for (cls, kind), t in sorted(by_kind.items()):
            print(f"{cls:28}{kind:20}{t['mutants']:>9}{t['new_clean']:>12}")
    if args.out:
        with open(args.out, "w") as o:
            for path, judged_, _b, records in results:
                for r in records if judged_ else []:
                    if r["new_clean"]:
                        o.write(f"CLEAN\t{r['cls']}\t{path}\t{r['line']}\t{r['desc']}\tbase_clean={r['base_clean']}\n")
    for title, found in (("REGRESSION (clean under NEW, refused under BASE)", regressions), ("CLEAN mutant of an expected class", expected_clean)):
        for path, r in found[:args.show]:
            print(f"  {title}: {path}:{r['line']}: {r['cls']}: {r['desc']}")
    print(f"lint_mutate: regressions {len(regressions)}, clean mutants of expected classes {len(expected_clean)}")
    return 1 if regressions or expected_clean else 0


if __name__ == "__main__":
    sys.exit(run())
