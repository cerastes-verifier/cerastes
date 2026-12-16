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

  Part B's string classes (record 0075 items 3, 5 and 18; they mutate the rows of a string atom, the clauses of a method with a ghost formal `sl_<stem>: Int`, in every method of the requested scope: run them with
  --scope contracts, and --scope trusted for the rows a bodyless method assumes):
  string-bound-dropped   the prologue row `requires (0 <= SL) && ((SL + 1) <= MAX)` dropped
  string-bound-lt        the row with `<` for `<=`
  string-bound-max       the row at another maximum (a 32-bit `size_t`'s)
  string-term-dropped    a terminator row `loc(block_of(P), offset_of(P) + SL).v_F == 0` (requires or ensures) dropped
  string-term-moved      the terminator at `SL + 1`
  string-term-ne         the terminator row with `!=` for `==`
  string-nonzero-dropped a nonzero row `forall k ... ==> (loc(block_of(P), k).v_F != 0)` dropped
  string-nonzero-reach   the nonzero row up to `SL + 1` (it would say the terminator is not 0)
  string-nonzero-eq      the nonzero row with `==` for `!=`
  string-count-short     the first value-permission row of the atom at the count `SL` for `(SL + 1)`
  string-formal-dropped  the ghost formal dropped from the head

  Part C's offset classes (record 0065 item 8; they mutate only the rows of a range atom based at `p + k`, `offset_of(X) + K` with K and N single
  tokens, in every method of the requested scope: run them with --scope contracts, the callees of the self-test are verified methods):
  offset-dropped-hi    the upper bound of one row without its offset (`(offset_of(X) + K) + N` as `offset_of(X) + N`)
  offset-dropped-lo    the lower bound of one row without its offset (`(offset_of(X) + K) <= k` as `offset_of(X) <= k`)
  offsets-differing    the upper bound of one row at another offset than the lower bound's (`K` as `(K + 1)` there)
  offset-count-dropped the upper bound of one row without its count
  shape-line-dropped   one of the three shape lines of a group (`0 <= K`, `0 <= N`, `((offset_of(X) + K) + N) <= len(block_of(X))`) dropped (not where the same line stands twice in the
                       method: a user's own `requires(0 <= k)` or K = N = 1 writes it again, and the mutant is equivalent)
  shape-bound-lt       the third shape line with `<` for `<=`
  shape-k-swapped      `0 <= K` stated of the count's token, or `0 <= N` of the offset's
  partner-offset-changed  every `ensures` line of the group's clause (rows and shape lines) at another offset (`K` as `(K + 1)`): the pair's partner rule alone
  partner-count-changed   every `ensures` line of the group at another count (`N` as `(N + N)`)
  row-offset-moved     ONE `ensures` row of the group with both bounds at another offset (`K` as `(K + 1)`), the shape lines and the other rows as they were
  partner-amount-changed  one `ensures` permission row of the group with its amount dropped (or, where it has none, given the method's first `Perm` formal)

  Part C's call classes (record 0065 item 8, the CALLERS' text: a call whose range is based at `p + k`; the group runs from the shape row
  `(((A != null && wf(A)) && 0 <= T) && 0 <= N) && ((offset_of(A) + T) + N) <= len(block_of(A))` to the call of the method; --scope contracts only: they mutate bodies):
  call-row-offset-dropped-lo  one quantified row over A with its lower bound without the offset (`(offset_of(A) + T) <= k` as `offset_of(A) <= k`)
  call-row-offset-dropped-hi  one row over A with its upper bound without the offset (`(offset_of(A) + T) + N` as `offset_of(A) + N`)
  call-row-count-dropped      one row over A with its upper bound without the count
  call-row-bounds-differing   one row over A whose upper bound reads another local (`T` as `N` there)
  call-row-zero-form          one row over A moved to the zero form (`offset_of(A) <= k && k < offset_of(A) + N`)
  call-shape-dropped          the shape row of the group dropped
  call-shape-offset-dropped   the shape row's third conjunct without the offset (`(offset_of(A) + N) <= len(..)`)
  call-binding-dropped        the assignment of T dropped
  call-binding-doubled        the assignment of T stated twice
  call-binding-wrong          the assignment of T given another value (`R` as `(R) + 1`)
  call-separation-end         a separation row (`assert !(...)`) of the group with one occurrence of `offset_of(A) + T` as `offset_of(A)`
  call-sum-interval           a sum form's interval (`((offset_of(B) + TB) <= k)) && (k < ((offset_of(B) + TB) + NB))`) of the other range without its offset

  Part C's loop classes (record 0065 items 8 and 25, the BODY of a function whose `requires` holds a range atom at an offset: the entry rows, the invariant conjuncts, the
  back-edge rows and the rows of the return over the formal X; --scope contracts only):
  loop-row-offset-dropped-lo   one `invariant` or `assert` row over X with its lower bound without the offset (`(offset_of(X) + K) <= k` as `offset_of(X) <= k`)
  loop-row-offset-dropped-hi   one such row with its upper bound without the offset (`(offset_of(X) + K) + N` as `offset_of(X) + N`)
  loop-row-count-dropped       one such row with its upper bound without the count
  loop-invariant-bounds-differing  one `invariant` row whose upper bound reads another offset (`K` as `(K + 1)` there)
  loop-assert-bounds-differing     one `assert` row (an entry row or a back-edge row, the other left as it was) whose bounds both read another offset
  loop-frame-offset-dropped    one test that a pointer lies in X's range (a cell place's guard, a read's interval frame) with its lower bound without the offset
  loop-frame-count-dropped     one such test with its upper bound without the count
  loop-sum-offset-dropped      one sum form of X's interval inside an amount (`(block_of(X) == block_of(Y)) && ((offset_of(X) + K) <= k)) ...`) without its offset
  loop-shape-offset-dropped    a shape line of the body (`((offset_of(X) + K) + N) <= len(block_of(X))`) without its offset

  Part C's tie classes (record 0065 items 10 and 25, P5: the index of a user quantifier and the tie between its read classes, any clause of any method; --scope contracts only):
  tie-true                     the tie `(qj == offset_of(Xj) + E ...)` of one class replaced by `true`
  tie-root-swapped             the root of one tie, `offset_of(Xj)`, replaced by another variable of the clause
  tie-first-offset-dropped     the first class's constant dropped from one tie only (`E` = `((q0 - offset_of(X)) - c)` as `(q0 - offset_of(X))` there; the lowering's C4-T0)
  tie-index-constant-dropped   one occurrence of `E` in the BODY (after the antecedent's `==>`; not the type range, not the tie) without its constant

  Part C's scalar-tie classes (record 0065 item 7, B5 of session 3: the tie `hvq_p_st(offset_of(p) +/- e) == hv_e0_st` of an `f__wf` method; --scope contracts only):
  scalar-tie-root-swapped      the pointer of the tie's slot, `offset_of(p)`, replaced by the offset of another pointer formal of the method
  scalar-tie-operator          the `+` or `-` of the slot replaced by `*`
  scalar-tie-tail-nonformal    the tail `e` of the slot replaced by a name that is no formal of the method
  scalar-tie-tail-heap         the tail `e` of the slot replaced by a heap read (`p.v_int`)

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
CLAUSE_OR_ROW_RE = re.compile(r"^\s*(requires|ensures|invariant|assert) ")
CLASSES = ("ensures-false", "row-dropped", "row-doubled", "count-restated", "clause-regrouped", "clause-regrouped-equiv",
           "witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled",
           "witness-comment-dropped", "loaded-restated", "witness-added-head", "witness-added-formal",
           "offset-dropped-hi", "offset-dropped-lo", "offsets-differing", "offset-count-dropped", "shape-line-dropped", "shape-bound-lt", "shape-k-swapped",
           "partner-offset-changed", "partner-count-changed", "partner-amount-changed", "row-offset-moved",
           "call-row-offset-dropped-lo", "call-row-offset-dropped-hi", "call-row-count-dropped", "call-row-bounds-differing", "call-row-zero-form",
           "call-shape-dropped", "call-shape-offset-dropped", "call-binding-dropped", "call-binding-doubled", "call-binding-wrong", "call-separation-end",
           "call-sum-interval",
           "loop-row-offset-dropped-lo", "loop-row-offset-dropped-hi", "loop-row-count-dropped", "loop-invariant-bounds-differing", "loop-assert-bounds-differing",
           "loop-frame-offset-dropped", "loop-frame-count-dropped", "loop-sum-offset-dropped", "loop-shape-offset-dropped",
           "tie-true", "tie-root-swapped", "tie-first-offset-dropped", "tie-index-constant-dropped",
           "k-binding-subterm", "k-bound-subterm",
           "scalar-tie-root-swapped", "scalar-tie-operator", "scalar-tie-tail-nonformal", "scalar-tie-tail-heap",
           "string-bound-dropped", "string-bound-lt", "string-bound-max", "string-term-dropped", "string-term-moved", "string-term-ne", "string-nonzero-dropped",
           "string-nonzero-reach", "string-nonzero-eq", "string-count-short", "string-formal-dropped")
OFFSET_CLASSES = frozenset(CLASSES[CLASSES.index("offset-dropped-hi"):CLASSES.index("call-row-offset-dropped-lo")])
CALL_CLASSES = frozenset(CLASSES[CLASSES.index("call-row-offset-dropped-lo"):CLASSES.index("loop-row-offset-dropped-lo")])
LOOP_CLASSES = frozenset(CLASSES[CLASSES.index("loop-row-offset-dropped-lo"):CLASSES.index("tie-true")])
TIE_CLASSES = frozenset(CLASSES[CLASSES.index("tie-true"):CLASSES.index("k-binding-subterm")])
K_CLASSES = frozenset(CLASSES[CLASSES.index("k-binding-subterm"):CLASSES.index("scalar-tie-root-swapped")])
SCALAR_TIE_CLASSES = frozenset(CLASSES[CLASSES.index("scalar-tie-root-swapped"):CLASSES.index("string-bound-dropped")])
STRING_CLASSES = frozenset(CLASSES[CLASSES.index("string-bound-dropped"):])
CONTROLS = frozenset({"clause-regrouped-equiv"})
DROPPED = "  // dropped by lint_mutate"
# the families of trusted methods the audits reported by (a method's kind is its name's longest matching prefix)
KINDS = ("alloc_arr_struct", "zero_arr_struct", "alloc_arr_row", "alloc_arr_mat", "zero_arr_row", "zero_arr_mat", "alloc_arr_", "zero_arr_", "copy_arr_",
         "alloc_struct_", "alloc_", "program_start", "f_", "pf_", "pg_")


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


_OFFSET_GROUP = re.compile(r"forall ([\w$']+): Int :: \{.*?\} \(\(\(offset_of\(([\w$']+)\) \+ ([\w$']+)\) <= \1\) && \(\1 < \(\(offset_of\(\2\) \+ \3\) \+ ([\w$']+)\)\)\)")
_SHAPE_LINE = re.compile(r"^(?:\(.*\) ==> \()?(0 <= [\w$']+|\(\(offset_of\([\w$']+\) \+ [\w$']+\) \+ [\w$']+\) <= len\(block_of\([\w$']+\)\))\)?$")
_ACC_AMOUNT = re.compile(r"(acc\(loc\(.+?\)\.[\w$']+)(, ([\w$']+))?\)")
_PERM_FORMAL = re.compile(r"[(,]\s*(amt_[0-9]+): Perm")


def offset_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """The offset classes of one method (record 0065 item 8, Part C): its range rows at `offset_of(X) + K` (K and N single tokens) and their shape lines."""
    out: list[Mutant] = []
    groups: dict[tuple[str, str, str, str], list[int]] = {}  # (kw, X, K, N) -> the quantified rows
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        gm = _OFFSET_GROUP.search(cm.group(3)) if cm else None
        if gm is None:
            continue
        groups.setdefault((cm.group(2), gm.group(2), gm.group(3), gm.group(4)), []).append(n)
        text = lines[n - 1]
        x, k, c = gm.group(2), gm.group(3), gm.group(4)
        full = f"((offset_of({x}) + {k}) + {c})"
        low = f"(offset_of({x}) + {k}) <= {gm.group(1)}"
        if "offset-dropped-hi" in classes:
            out.append(Mutant("offset-dropped-hi", n, f"{meth.name}: a row's upper bound without its offset", {n: text.replace(full, f"(offset_of({x}) + {c})", 1)}))
        if "offset-dropped-lo" in classes:
            out.append(Mutant("offset-dropped-lo", n, f"{meth.name}: a row's lower bound without its offset", {n: text.replace(low, f"offset_of({x}) <= {gm.group(1)}", 1)}))
        if "offsets-differing" in classes:
            out.append(Mutant("offsets-differing", n, f"{meth.name}: a row's upper bound at another offset", {n: text.replace(full, f"((offset_of({x}) + ({k} + 1)) + {c})", 1)}))
        if "offset-count-dropped" in classes:
            out.append(Mutant("offset-count-dropped", n, f"{meth.name}: a row's upper bound without its count", {n: text.replace(full, f"(offset_of({x}) + {k})", 1)}))
        if "row-offset-moved" in classes and cm.group(2) == "ensures":
            out.append(Mutant("row-offset-moved", n, f"{meth.name}: one `ensures` row at another offset", {n: text.replace(f"offset_of({x}) + {k})", f"offset_of({x}) + ({k} + 1))")}))
    if not groups:
        return out
    ks = {g[2] for g in groups}
    cs = {g[3] for g in groups}
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        sm = _SHAPE_LINE.match(cm.group(3).strip()) if cm else None
        if sm is None:
            continue
        shape = sm.group(1)
        text = lines[n - 1]
        # the real text states a line twice where a user's own `requires(0 <= i)` or a count equal to the offset (`0 <= 1`, K = N = 1) writes the shape line's text: the copy stands, so a mutant of one
        # of the two is EQUIVALENT (the same facts hold) and is not generated
        if sum(1 for m in meth.rows if lines[m - 1].strip() == text.strip()) > 1:
            continue
        zero = re.fullmatch(r"0 <= ([\w$']+)", shape)
        if zero is not None and zero.group(1) not in ks | cs:
            continue
        if zero is None and not any(shape.split(" <= len(")[0] == f"((offset_of({g[1]}) + {g[2]}) + {g[3]})" and cm.group(2) == g[0] for g in groups):
            continue
        if "shape-line-dropped" in classes:
            out.append(Mutant("shape-line-dropped", n, f"{meth.name}: a shape line dropped", drops={n}))
        if zero is None and "shape-bound-lt" in classes:
            out.append(Mutant("shape-bound-lt", n, f"{meth.name}: a shape line with `<` for `<=`", {n: text.replace(" <= len(", " < len(", 1)}))
        if zero is not None and "shape-k-swapped" in classes:
            other = sorted((ks | cs) - {zero.group(1)})
            if other:
                out.append(Mutant("shape-k-swapped", n, f"{meth.name}: `0 <= {zero.group(1)}` stated of `{other[0]}`", {n: text.replace(f"0 <= {zero.group(1)}", f"0 <= {other[0]}", 1)}))
    ens = [n for n in meth.rows if lines[n - 1].lstrip().startswith("ensures ")]
    for kw_, x, k, c in sorted({g for g in groups if g[0] == "ensures"}):
        if not any(g[0] == "requires" and g[1] == x for g in groups):
            continue
        if "partner-offset-changed" in classes:
            edits = {}
            for n in ens:
                t = lines[n - 1]
                t2 = t.replace(f"offset_of({x}) + {k})", f"offset_of({x}) + ({k} + 1))")
                if re.search(rf"(?<![\w$'])0 <= {re.escape(k)}\)?$", t2):
                    t2 = re.sub(rf"0 <= {re.escape(k)}(\)?)$", rf"0 <= ({k} + 1)\1", t2)
                if t2 != t:
                    edits[n] = t2
            if edits:
                out.append(Mutant("partner-offset-changed", min(edits), f"{meth.name}: the `ensures` group of `{x}` at another offset", edits))
        if "partner-count-changed" in classes:
            edits = {}
            for n in ens:
                t = lines[n - 1]
                t2 = re.sub(rf"\) \+ {re.escape(c)}\)", f") + ({c} + {c}))", t)
                t2 = re.sub(rf"0 <= {re.escape(c)}(\)?)$", rf"0 <= ({c} + {c})\1", t2)
                if t2 != t:
                    edits[n] = t2
            if edits:
                out.append(Mutant("partner-count-changed", min(edits), f"{meth.name}: the `ensures` group of `{x}` at another count", edits))
        if "partner-amount-changed" in classes:
            perm = _PERM_FORMAL.search(" ".join(lines[meth.line - 1:meth.line + 1]))
            for n in ens:
                t = lines[n - 1]
                if not _OFFSET_GROUP.search(t):
                    continue
                am = _ACC_AMOUNT.search(t)
                if am is None:
                    continue
                if am.group(3) is not None:
                    t2 = t[:am.start()] + am.group(1) + ")" + t[am.end():]
                elif perm is not None:
                    t2 = t[:am.start()] + am.group(1) + f", {perm.group(1)})" + t[am.end():]
                else:
                    continue
                out.append(Mutant("partner-amount-changed", n, f"{meth.name}: a permission row of `{x}` with another amount", {n: t2}))
    return out


_CALL_SHAPE = re.compile(r"^\s*assert \(\(\(\((?P<a>[\w$']+) != null\) && .* && \(0 <= (?P<t>[\w$']+)\)\) && \(0 <= (?P<n>[\w$']+)\)\) && "
                         r"\(\(\(offset_of\((?P=a)\) \+ (?P=t)\) \+ (?P=n)\) <= len\(block_of\((?P=a)\)\)\)$")
_CALL_STMT = re.compile(r"^\s*(?:[\w$']+(?:, [\w$']+)* := )?(?P<f>f_[\w$']+)\((?P<args>.*)\)$")


def call_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The call classes: per range at an offset passed to a call, the rows, the shape row, the bindings, the separation rows and the sum forms between
    the shape row and the call (record 0065 item 8; the window of `lint_offset_calls`, found here by its own regexes)."""
    out: list[Mutant] = []
    groups: list[tuple[int, int, str, str, str]] = []  # (shape line, call line, A, T, N)
    for i, text in enumerate(lines):
        sm = _CALL_SHAPE.match(text)
        if sm is None:
            continue
        for j in range(i + 1, min(len(lines), i + 400)):
            cm = _CALL_STMT.match(lines[j])
            if cm is not None and sm.group("a") in [x.strip() for x in cm.group("args").split(",")]:
                groups.append((i + 1, j + 1, sm.group("a"), sm.group("t"), sm.group("n")))
                break
    for q, call, a, t, cn in groups:
        low = f"(offset_of({a}) + {t}) <= k"
        full = f"((offset_of({a}) + {t}) + {cn})"
        for n in range(q, call):
            text = lines[n - 1]
            head = text.split("==>")[0]
            if text.lstrip().startswith("assert forall") and f"loc(block_of({a}), k)" in head and low in head:
                if "call-row-offset-dropped-lo" in classes:
                    out.append(Mutant("call-row-offset-dropped-lo", n, "a call row's lower bound without its offset", {n: text.replace(low, f"offset_of({a}) <= k", 1)}))
                if "call-row-offset-dropped-hi" in classes and full in text:
                    out.append(Mutant("call-row-offset-dropped-hi", n, "a call row's upper bound without its offset", {n: text.replace(full, f"(offset_of({a}) + {cn})", 1)}))
                if "call-row-count-dropped" in classes and full in text:
                    out.append(Mutant("call-row-count-dropped", n, "a call row's upper bound without its count", {n: text.replace(full, f"(offset_of({a}) + {t})", 1)}))
                if "call-row-bounds-differing" in classes and full in text and t != cn:
                    out.append(Mutant("call-row-bounds-differing", n, "a call row's upper bound at another local",
                                      {n: text.replace(full, f"((offset_of({a}) + {cn}) + {cn})", 1)}))
                if "call-row-zero-form" in classes and full in text:
                    out.append(Mutant("call-row-zero-form", n, "a call row at the zero form", {n: text.replace(f"(({low}) && (k < {full}))", f"((offset_of({a}) <= k) && (k < (offset_of({a}) + {cn})))", 1)}))
            if "call-separation-end" in classes and text.lstrip().startswith("assert !(") and f"(offset_of({a}) + {t})" in text:
                out.append(Mutant("call-separation-end", n, "a separation row's end without the offset", {n: text.replace(f"(offset_of({a}) + {t})", f"offset_of({a})", 1)}))
            if "call-sum-interval" in classes and text.lstrip().startswith("assert forall") and "? " in text:
                for bm in re.finditer(r"\(\(offset_of\(([\w$']+)\) \+ ([\w$']+)\) <= k\)\) && \(k < \(\(offset_of\(\1\) \+ \2\) \+ ([\w$']+)\)\)", text):
                    b, tb = bm.group(1), bm.group(2)
                    out.append(Mutant("call-sum-interval", n, "a sum form's interval without its offset",
                                      {n: text[:bm.start()] + f"(offset_of({b}) <= k)) && (k < (offset_of({b}) + {bm.group(3)}))" + text[bm.end():]}))
        if "call-shape-dropped" in classes:
            out.append(Mutant("call-shape-dropped", q, "the shape row dropped", drops={q}))
        if "call-shape-offset-dropped" in classes:
            out.append(Mutant("call-shape-offset-dropped", q, "the shape row's third conjunct without the offset",
                              {q: lines[q - 1].replace(f"(((offset_of({a}) + {t}) + {cn}) <= len", f"((offset_of({a}) + {cn}) <= len", 1)}))
        binds = [k for k in range(0, q - 1) if re.match(rf"^\s*{re.escape(t)} := ", lines[k])]
        if binds:
            b = binds[-1] + 1
            if "call-binding-dropped" in classes:
                out.append(Mutant("call-binding-dropped", b, "the offset's binding dropped", drops={b}))
            if "call-binding-doubled" in classes:
                out.append(Mutant("call-binding-doubled", b, "the offset's binding stated twice", double_after=b))
            if "call-binding-wrong" in classes:
                m = re.match(rf"^(\s*{re.escape(t)} := )(.*)$", lines[b - 1])
                if m is not None:
                    out.append(Mutant("call-binding-wrong", b, "the offset's binding at another value", {b: f"{m.group(1)}({m.group(2)}) + 1"}))
    return [m for m in out if m.drops or m.double_after or any(lines[n - 1] != t for n, t in m.edits.items())]


def loop_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """The loop classes of one method with a body: its `requires` rows at an offset give the groups (X, K, N); the lines of the body are mutated
    (the window of `lint_offset_loops`, found here by its own regexes)."""
    out: list[Mutant] = []
    if not meth.has_body or not meth.rows:
        return out
    groups: set[tuple[str, str, str]] = set()
    for n in meth.rows:
        cm = CLAUSE_RE.match(lines[n - 1])
        gm = _OFFSET_GROUP.search(cm.group(3)) if cm else None
        if cm is not None and gm is not None and cm.group(2) == "requires":
            groups.add((gm.group(2), gm.group(3), gm.group(4)))
    if not groups:
        return out
    start = meth.rows[-1]
    while start < len(lines) and not lines[start].startswith("{"):
        start += 1
    end = start + 1
    while end < len(lines) and not lines[end].startswith("}"):
        end += 1
    for n in range(start + 2, end + 1):
        text = lines[n - 1]
        kind = text.lstrip().split(" ", 1)[0]
        for x, k, c in sorted(groups):
            low = f"(offset_of({x}) + {k})"
            full = f"({low} + {c})"
            if kind in ("invariant", "assert") and "forall" in text and f"loc(block_of({x}), k)" in text.split("==>")[0] and f"(({low} <= k) && (k < {full}))" in text:
                if "loop-row-offset-dropped-lo" in classes:
                    out.append(Mutant("loop-row-offset-dropped-lo", n, f"{meth.name}: a body row over {x}, lower bound without the offset", {n: text.replace(f"({low} <= k)", f"(offset_of({x}) <= k)", 1)}))
                if "loop-row-offset-dropped-hi" in classes:
                    out.append(Mutant("loop-row-offset-dropped-hi", n, f"{meth.name}: a body row over {x}, upper bound without the offset", {n: text.replace(full, f"(offset_of({x}) + {c})", 1)}))
                if "loop-row-count-dropped" in classes:
                    out.append(Mutant("loop-row-count-dropped", n, f"{meth.name}: a body row over {x}, upper bound without the count", {n: text.replace(full, low, 1)}))
                if kind == "invariant" and "loop-invariant-bounds-differing" in classes:
                    out.append(Mutant("loop-invariant-bounds-differing", n, f"{meth.name}: an invariant row over {x}, upper bound at another offset",
                                      {n: text.replace(full, f"((offset_of({x}) + ({k} + 1)) + {c})", 1)}))
                if kind == "assert" and "loop-assert-bounds-differing" in classes:
                    out.append(Mutant("loop-assert-bounds-differing", n, f"{meth.name}: an entry or back-edge row over {x}, both bounds at another offset",
                                      {n: text.replace(f"(offset_of({x}) + {k})", f"(offset_of({x}) + ({k} + 1))")}))
            for fm in re.finditer(rf"\(\(block_of\(.*?\) == block_of\({re.escape(x)}\)\) && \({re.escape(low)} <= offset_of\(", text):
                if "loop-frame-offset-dropped" in classes:
                    a, b = fm.start(), fm.end()
                    out.append(Mutant("loop-frame-offset-dropped", n, f"{meth.name}: a test that a pointer lies in the range of {x}, lower bound without the offset",
                                      {n: text[:a] + text[a:b].replace(low, f"offset_of({x})", 1) + text[b:]}))
                if "loop-frame-count-dropped" in classes and full in text[fm.end():]:
                    cut = text.index(full, fm.end())
                    out.append(Mutant("loop-frame-count-dropped", n, f"{meth.name}: a test that a pointer lies in the range of {x}, upper bound without the count",
                                      {n: text[:cut] + low + text[cut + len(full):]}))
            if "loop-sum-offset-dropped" in classes:
                for sm in re.finditer(rf"\(block_of\({re.escape(x)}\) == block_of\([\w$']+\)\) && \({re.escape(low)} <= k\)\) && \(k < {re.escape(full)}\)", text):
                    seg = sm.group(0)
                    out.append(Mutant("loop-sum-offset-dropped", n, f"{meth.name}: a sum form of the range of {x}, without its offset",
                                      {n: text[:sm.start()] + seg.replace(low, f"offset_of({x})", 1).replace(full, f"(offset_of({x}) + {c})", 1) + text[sm.end():]}))
            if "loop-shape-offset-dropped" in classes and f"({full} <= len(block_of({x})))" in text and kind == "assert":
                out.append(Mutant("loop-shape-offset-dropped", n, f"{meth.name}: a shape line of the body over {x} without its offset",
                                  {n: text.replace(f"({full} <= len(block_of({x})))", f"((offset_of({x}) + {c}) <= len(block_of({x})))", 1)}))
    return [m for m in out if any(lines[n - 1] != t for n, t in m.edits.items())]


def _balanced_end(text: str, start: int) -> int:
    """The index one past the `)` that closes the `(` at `start`."""
    depth = 0
    for i in range(start, len(text)):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        if depth == 0:
            return i + 1
    return -1


_TIE_RE = re.compile(r"\((q[1-9][0-9]*) == ")
_INDEX_WITH_CONSTANT = re.compile(r"\(\(q0 - offset_of\(([\w$']+)\)\) [-+] [0-9]+\)")


def tie_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """The tie classes of one file: every line of a method's own clause that holds `forall q0: Int, q1: Int ...` (a user quantifier of two classes or more)."""
    out: list[Mutant] = []
    for n, text in enumerate(lines, 1):
        if not CLAUSE_OR_ROW_RE.match(text) or "forall q0: Int, q1: Int" not in text:
            continue
        for tm in _TIE_RE.finditer(text):
            end = _balanced_end(text, tm.start())
            if end < 0:
                continue
            tie = text[tm.start():end]
            if "tie-true" in classes:
                out.append(Mutant("tie-true", n, f"the tie of {tm.group(1)} replaced by `true`", {n: text[:tm.start()] + "true" + text[end:]}))
            rm = re.search(r"offset_of\(([\w$']+)\)", tie)
            others = sorted({v for v in re.findall(r"offset_of\(([\w$']+)\)", text) if rm is not None and v != rm.group(1)})
            if "tie-root-swapped" in classes and rm is not None:
                repl = others[0] if others else "p_zz__9"
                out.append(Mutant("tie-root-swapped", n, f"the root of the tie of {tm.group(1)} swapped",
                                  {n: text[:tm.start()] + tie.replace(f"offset_of({rm.group(1)})", f"offset_of({repl})", 1) + text[end:]}))
            im = _INDEX_WITH_CONSTANT.search(tie)
            if "tie-first-offset-dropped" in classes and im is not None:
                out.append(Mutant("tie-first-offset-dropped", n, f"the constant of the first class dropped from the tie of {tm.group(1)} only",
                                  {n: text[:tm.start()] + tie.replace(im.group(0), f"(q0 - offset_of({im.group(1)}))", 1) + text[end:]}))
            if "tie-index-constant-dropped" in classes:
                body_at = text.find(" ==> ", text.find("forall q0"))  # an occurrence AFTER the antecedent: the type range is the older rules' (it would be refused without this rule)
                for bm in _INDEX_WITH_CONSTANT.finditer(text):
                    if bm.start() > body_at >= 0 and not (tm.start() <= bm.start() < end):
                        out.append(Mutant("tie-index-constant-dropped", n, "one occurrence of the first class's index outside the tie without its constant",
                                          {n: text[:bm.start()] + f"(q0 - offset_of({bm.group(1)}))" + text[bm.end():]}))
                        break
        # one mutant per class per line is enough: the rest of the ties of the line are the same clause
    seen: set[tuple[str, int]] = set()
    unique = []
    for m in out:
        if (m.cls, m.line) not in seen or m.cls == "tie-true":
            seen.add((m.cls, m.line))
            unique.append(m)
    return [m for m in unique if any(lines[n - 1] != t for n, t in m.edits.items())]


_K_TOKEN = re.compile(r"true|false|[0-9]+|[A-Za-z_$][\w$']*|<=|>=|==|!=|&&|\|\||[-+*/%<>?:]")
_K_FLIP = {"true": "false", "false": "true", "-": "+", "+": "-", "*": "+", "/": "*", "%": "*", "<": ">", ">": "<", "<=": ">=", ">=": "<=", "&&": "||", "||": "&&",
           "==": "!="}


def k_subterm_texts(k: str) -> list[str]:
    """Every text that differs from the K expression `k` (`(p_b__1 ? 1 : 0)`, `(2 - 1)`) in ONE sub-term: a literal or an operator or a truth value changed,
    the two arms of a conditional swapped."""
    out: list[str] = []
    for m in _K_TOKEN.finditer(k):
        w = m.group(0)
        new = _K_FLIP.get(w)
        if w.isdigit():
            new = str(int(w) + 1)
        if new is not None:
            out.append(k[:m.start()] + new + k[m.end():])
        if w.isdigit() and int(w) > 0:
            out.append(k[:m.start()] + str(int(w) - 1) + k[m.end():])
    cm = re.fullmatch(r"\((.+) \? (.+) : (.+)\)", k)
    if cm is not None and cm.group(2) != cm.group(3):
        out.append(f"({cm.group(1)} ? {cm.group(3)} : {cm.group(2)})")
    return [t for t in dict.fromkeys(out) if t != k]


def _k_compound(k: str) -> bool:
    return k.startswith("(") and " " in k and _balanced_end(k, 0) == len(k)


_K_ANCHOR = re.compile(r"\(offset_of\([\w$']+\) \+ (?=\()|(?<![\w$'])0 <= (?=\()")


def k_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Question 540, item 1: a K that is a compound expression (`(p_b__1 ? 1 : 0)`, `(2 - 1)`).  `k-binding-subterm`: in the CALLER the local the shape row names as
    the offset `t` is bound to K with the actuals put for the formals (`t__6 := true ? 1 : 0`): one sub-term of that right side changed.  `k-bound-subterm`: in
    a row, a shape line or a `0 <= K` line, ONE occurrence of K (one bound of a quantified row, the shape line's, the non-negativity line's) with one sub-term changed
    and the others kept."""
    out: list[Mutant] = []
    if "k-binding-subterm" in classes:
        for q, text in enumerate(lines, 1):
            sm = _CALL_SHAPE.match(text)
            if sm is None:
                continue
            t = sm.group("t")
            bind = [(n, l) for n, l in enumerate(lines[:q - 1], 1) if re.match(rf"^\s*{re.escape(t)} := ", l)]
            if len(bind) != 1:
                continue
            n, l = bind[0]
            head, rhs = l.split(" := ", 1)
            if not re.search(r"[ ?]", rhs.strip()):
                continue  # an atom (a literal, a name): not a compound K
            for new in k_subterm_texts(f"({rhs.strip()})"):
                out.append(Mutant("k-binding-subterm", n, f"the offset of the call's range, `{rhs.strip()}`, with one sub-term changed: `{new[1:-1]}`", {n: f"{head} := {new[1:-1]}"}))
    if "k-bound-subterm" in classes:
        for n, text in enumerate(lines, 1):
            if not CLAUSE_OR_ROW_RE.match(text) or "offset_of(" not in text and "0 <= (" not in text:
                continue
            for am in _K_ANCHOR.finditer(text):
                if am.group(0).endswith("0 <= ") and not text.lstrip().startswith(("requires", "ensures")):
                    continue  # the `0 <= K` conjunct of a BODY shape row is read by no rule, for a K of any grammar (an admission, pinned in test_lint_viper.py)
                end = _balanced_end(text, am.end())
                k = text[am.end():end] if end > 0 else ""
                if not k or not _k_compound(k):
                    continue
                for new in k_subterm_texts(k):
                    out.append(Mutant("k-bound-subterm", n, f"one occurrence of the offset `{k}` with one sub-term changed: `{new}`", {n: text[:am.end()] + new + text[end:]}))
    return [m for m in out if any(lines[n - 1] != t for n, t in m.edits.items())]


_SCALAR_TIE = re.compile(r"^(?P<head>\s*requires (?P<g>hvq_[\w$']+_(?:pre|post))\(offset_of\()(?P<p>[\w$']+)\) (?P<op>[+-]) (?P<tail>.+)\) == (?P<hv>hv_[\w$']+)$")


def scalar_tie_mutants(lines: list[str], classes: frozenset[str]) -> list[Mutant]:
    """Record 0065 item 7 (B5): the scalar tie of an `f__wf` method, `requires hvq_p_st(offset_of(p) + e) == hv_e0_st` (the slot of the element read), `-` for a slot below the
    pointer.  Each class changes one thing of the tie's slot; the lint reads the slot's pointer, its operator, its tail (a heap-free expression over the method's formals)."""
    out: list[Mutant] = []
    method_formals: list[str] = []
    for n, text in enumerate(lines, 1):
        mm = re.match(r"^method [^\s(]+\((.*?)\)(?: returns \(.*?\))?(?: //.*)?$", text)
        if mm:
            method_formals = re.findall(r"([\w$']+):", mm.group(1))
            continue
        m = _SCALAR_TIE.match(text)
        if m is None:
            continue
        p, tail = m.group("p"), m.group("tail")

        def put(new_head_p: str, op: str, new_tail: str) -> str:
            return f"{m.group('head')}{new_head_p}) {op} {new_tail}) == {m.group('hv')}"
        if "scalar-tie-root-swapped" in classes:
            for other in method_formals:
                if other != p and other.startswith("p_"):
                    out.append(Mutant("scalar-tie-root-swapped", n, f"the slot of the tie of `{m.group('g')}` over `offset_of({other})` instead of `offset_of({p})`", {n: put(other, m.group("op"), tail)}))
        if "scalar-tie-operator" in classes:
            out.append(Mutant("scalar-tie-operator", n, f"the `{m.group('op')}` of the slot of the tie of `{m.group('g')}` replaced by `*`", {n: put(p, "*", tail)}))
        if "scalar-tie-tail-nonformal" in classes:
            out.append(Mutant("scalar-tie-tail-nonformal", n, f"the tail of the slot of the tie of `{m.group('g')}` replaced by a name that is no formal", {n: put(p, m.group("op"), "zz__9")}))
        if "scalar-tie-tail-heap" in classes:
            out.append(Mutant("scalar-tie-tail-heap", n, f"the tail of the slot of the tie of `{m.group('g')}` replaced by a heap read", {n: put(p, m.group("op"), f"{p}.v_int")}))
    return out


_STR_HEAD_SL = re.compile(r"(?<![\w$'])sl_([A-Za-z_][\w$']*): Int")


def string_mutants(lines: list[str], meth: Method, classes: frozenset[str]) -> list[Mutant]:
    """Part B's string classes: the rows of the atom of each ghost formal `sl_<stem>` of the method (record 0075 items 3 and 5; the text the lowering writes, `part-b-vir.md` 3.1 and 3.2)."""
    out: list[Mutant] = []
    head = lines[meth.line - 1]
    for stem in _STR_HEAD_SL.findall(head):
        p, sl = f"p_{stem}", f"sl_{stem}"
        e = re.escape
        bound = re.compile(rf"^(\s*)requires \(0 <= {e(sl)}\) && \(\({e(sl)} \+ 1\) <= 18446744073709551615\)$")
        term = re.compile(rf"^(\s*)(requires|ensures) loc\(block_of\({e(p)}\), offset_of\({e(p)}\) \+ {e(sl)}\)\.v_(schar|uchar) == 0$")
        nonzero = re.compile(rf"^(\s*)(requires|ensures) forall k: Int :: \{{ loc\(block_of\({e(p)}\), k\) \}} \(\(offset_of\({e(p)}\) <= k\) && \(k < \(offset_of\({e(p)}\) \+ {e(sl)}\)\)\) ==> \(loc\(block_of\({e(p)}\), k\)\.v_(schar|uchar) != 0\)$")
        count = re.compile(rf"\(offset_of\({e(p)}\) \+ \({e(sl)} \+ 1\)\)")
        counted = False
        for n in meth.rows:
            text = lines[n - 1]
            if bound.match(text):
                if "string-bound-dropped" in classes:
                    out.append(Mutant("string-bound-dropped", n, f"{meth.name}: the bound row of `{sl}` dropped", drops={n}))
                if "string-bound-lt" in classes:
                    out.append(Mutant("string-bound-lt", n, f"{meth.name}: the bound row of `{sl}` with `<`", {n: text.replace(") <= 18446744073709551615)", ") < 18446744073709551615)")}))
                if "string-bound-max" in classes:
                    out.append(Mutant("string-bound-max", n, f"{meth.name}: the bound row of `{sl}` at 4294967295", {n: text.replace("18446744073709551615", "4294967295")}))
            elif term.match(text):
                if "string-term-dropped" in classes:
                    out.append(Mutant("string-term-dropped", n, f"{meth.name}: a terminator row of `{p}` dropped", drops={n}))
                if "string-term-moved" in classes:
                    out.append(Mutant("string-term-moved", n, f"{meth.name}: a terminator row of `{p}` at `{sl} + 1`", {n: text.replace(f"+ {sl})", f"+ ({sl} + 1))", 1)}))
                if "string-term-ne" in classes:
                    out.append(Mutant("string-term-ne", n, f"{meth.name}: a terminator row of `{p}` with `!=`", {n: text.replace(" == 0", " != 0")}))
            elif nonzero.match(text):
                if "string-nonzero-dropped" in classes:
                    out.append(Mutant("string-nonzero-dropped", n, f"{meth.name}: a nonzero row of `{p}` dropped", drops={n}))
                if "string-nonzero-reach" in classes:
                    out.append(Mutant("string-nonzero-reach", n, f"{meth.name}: a nonzero row of `{p}` up to `{sl} + 1`", {n: text.replace(f"(offset_of({p}) + {sl})", f"(offset_of({p}) + ({sl} + 1))", 1)}))
                if "string-nonzero-eq" in classes:
                    out.append(Mutant("string-nonzero-eq", n, f"{meth.name}: a nonzero row of `{p}` with `==`", {n: text.replace(" != 0)", " == 0)")}))
            elif not counted and text.lstrip().startswith("requires forall") and count.search(text) and ".v_" in text and "acc(" in text:
                counted = True
                if "string-count-short" in classes:
                    out.append(Mutant("string-count-short", n, f"{meth.name}: the value-permission row of `{p}` at the count `{sl}`", {n: count.sub(f"(offset_of({p}) + {sl})", text, 1)}))
        if "string-formal-dropped" in classes:
            new = re.sub(rf"\s*{re.escape(sl)}: Int,", "", head, count=1)
            if new != head:
                out.append(Mutant("string-formal-dropped", meth.line, f"{meth.name}: the ghost formal `{sl}` dropped from the head", {meth.line: new}))
    return out


def generate(lines: list[str], classes: frozenset[str], scope: str) -> list[Mutant]:
    """Every mutant of the requested classes of one file, in a deterministic order."""
    meths = methods_of(lines)
    types = struct_types(lines)
    out: list[Mutant] = []
    in_scope = [m for m in meths if scope == "contracts" or not m.has_body]
    if classes & OFFSET_CLASSES:
        for meth in in_scope:
            out += offset_mutants(lines, meth, classes)
    if classes & STRING_CLASSES:
        for meth in in_scope:
            out += string_mutants(lines, meth, classes)
    if classes & CALL_CLASSES and scope == "contracts":
        out += call_mutants(lines, classes)
    if classes & LOOP_CLASSES and scope == "contracts":
        for meth in meths:
            out += loop_mutants(lines, meth, classes)
    if classes & TIE_CLASSES and scope == "contracts":
        out += tie_mutants(lines, classes)
    if classes & K_CLASSES and scope == "contracts":
        out += k_mutants(lines, classes)
    if classes & SCALAR_TIE_CLASSES and scope == "contracts":
        out += scalar_tie_mutants(lines, classes)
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
