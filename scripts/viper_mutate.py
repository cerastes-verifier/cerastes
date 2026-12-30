#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The Silicon mutation check (record 0067 item 2): which checked rows of a must-fail test's Viper does no twin exercise?

    viper_mutate.py --vpr-dir <dir of kept .vpr + .vpr.map> [--classes a,b] [--rows expected|all] [--max-per-class N]
                    [--seed S] [--jobs N] [--out FILE.jsonl] [--summary] <test file | dir>...

For every test with an `expect: error` line, the kept Viper (`<vpr-dir>/<test path>.<mode>.vpr` and `.vpr.map`, the layout of
scripts/regen_vpr.py and build/vpr; the first mode of the test that has a file) is mutated in memory, one mutant at a time, and Silicon
is run on each mutant.  The errors Silicon reports are mapped to C lines through the `.vpr.map` exactly as the driver does
(src/driver/report.cpp `map_errors`: the entry of the same Viper line and the same Viper error id gives the category and the C line).

The mutants model an encoder that drops or weakens one row (`CLASSES`):

  assert-dropped     a body `assert` row replaced by a comment line (its map entries dropped, the numbering kept)
  exhale-dropped     an `exhale` statement of a method body removed (audit A3 finding 10: the scope-exit and range exhales).  An `exhale` has no map
                     entry, so the targets are the `exhale` lines of every method that holds a mutated check row
  clause-dropped     a `requires`, `ensures` or `invariant` row dropped
  conjunct-dropped   one conjunct of a row's top-level `&&` chain (the first, or the last) dropped; the chain is the consequent after the last
                     top-level `==>`, or the whole row
  bound-widened      the first `<` and the first `<=` of the row, each weakened by one (`a < b` as `a < (b + 1)`; `a <= k` as `(a - 1) <= k` for a variable k)
  bound-strengthened the same mutation where the `<` or `<=` stands under an odd number of `!` and guards of `==>` (`polarity`): it makes the row
                     STRONGER (most of them: the overflow rows are `!(a < MIN || MAX < a)`)
  bound-moved        the same mutation where the row's direction is not known (`<==>`, the condition of a `?:` that is not `(c ? 1 : 0) != 0`)
  amount-raised      an explicit amount `acc(x.f, a)` raised to `write`
  guard-true         the guard of `G ==> C` (the first top-level `==>`) replaced by `true`
  measure-dropped    the `decreases` clause of a method (record 0073 item 10: the method's instance measure, `decreases PL(p)`), the whole line, for a
                     method that holds a `termination` row at a C line the test expects an error at (the caller of the non-descending call); with
                     `--rows all`, every method that holds a `termination` row.  A `decreases` clause carries no check line of its own (the error
                     is reported at the call), so no other class reaches it.  KILLED means an expected `termination` error is lost (the mutant verifies
                     or reports fewer of them at a line): an extra error, or a lost error of another category, is a survivor (`judge_measure`).  A test
                     that expects a `termination` error at a call and gets no mutant is named on stderr

The five classes of a kept walk (record 0077 item 13: where a give-back stands is not derivable from the text, so this check is its check).  They
are read from the walk's own lines by positive identification (`walk_shapes`), not from the map's check rows, so they run for every case whose
Viper holds a walk, a `verified` test's too (the lane: a dropped give-back must make a must-verify test fail; `verified` cases have these classes
only, and a mutant that still verifies is their survivor):

  walk-giveback-dropped  a give-back's whole block, `if (... perm(W(w_c_N, w_h_N)) > none ...) { ... }`, removed (over a user's predicate `W` carries the
                         clause's conditions, and the step's `else` stands inside its `if`)
  walk-giveback-moved    the same block moved behind the next statement of its method (behind the block it closes, where it is that block's last;
                         no mutant where the next statement is a `goto`: that is the dropped class); a `label`, a `var` and the assignment of a
                         literal or a name to a variable the block does not mention are passed too: the block behind them is the same program
  walk-step-dropped      a step's whole `if (v != w_p_N) { ... package ... }` removed, its `else` with it; no mutant (nor a link row's) for a step
                         that no assignment of `v` stands before since `w_p_N := v`, a `return` before the advance: its guard is false; in a
                         `return`'s landing, which stands behind all of the loop's text, the line that counts is each jump to it, not the step
  walk-linkrow-dropped   the link row `assert (w_p_N != null) && (...)` of a step removed; not for a `verified` case, which cannot exercise a row
  walk-wc-dropped        `w_c_N := v` behind a step that a jump takes (`break`, `return`, a landing), removed; no mutant where the label the jump
                         goes to states the same assignment again (a `break`'s does)

The four classes of the condition of a chain's `unfold` (record 0073 item 19: `if (C && r != null && ...) { unfold ... }`).  No row of the map is about `C`
(the guard only decides whether a sound exchange happens), so the check is read from the text (the lint's `chain_blocks` and `chain_condition_split`), for every
case whose Viper holds such a condition, a `verified` test's too (a mutant that still verifies is its survivor):

  chain-cond-false    `C` replaced by `false`: the step never fires, so a read where `C` is true and the node is closed must lose its `unfold`
  chain-cond-dropped  `C` removed: item 18's step, which opens whatever the link holds where the flag is false
  chain-cond-negated  `C` replaced by `!(C)`
  chain-cond-side     one side of a merged condition dropped (`C1 || C2` to `C1`, and to `C2`; of more sides, one at a time): the read under the dropped side
                      must lose its `unfold`

A walk (numbered N) for which no give-back or no step is identified is named on stderr.  `--summary` lists every surviving walk mutant.

The four classes of a freeze (record 0078 item 2: a `const` local's cell gives half its permission up where its initialization ends; a lowering that
drops, repeats or misplaces that row, or an exit that states another amount, is not seen by the map's check rows) are read the same way, from the text
(`freeze_shapes`): a scalar leaf's freeze is `exhale acc(P.v_T, write / 2) && acc(P.d_T, write / 2)`, an array leaf's a call `fz_arr_<t>(x, n)` (no
`exhale` line, so `exhale-dropped` cannot reach it), an exit row an `assert` of `== (write / 2)` or `!= (write / 2)` on a place frozen in the same
method.  They run for `verified` cases too (a mutant that still verifies is their survivor):

  freeze-dropped      the freeze (the `exhale`, or the `fz_arr_` call) removed
  freeze-doubled      the freeze written twice on its line
  freeze-moved        the last store into the frozen place before the freeze, and the rows after it, moved behind the freeze (no mutant where the
                      method holds no such store: an array or a structure the front end fills otherwise)
  freeze-exit-write   one exit row states `write` where it stated `write / 2` (no mutant for a row behind a `goto`, which no run reaches)

By default (`--rows expected`) the rows mutated are the CHECK rows (an `assert`, `requires`, `ensures` or `invariant` line with a map entry whose category is not `internal`) that map to a C line the test
expects an error at: the rows the twin is about.  `--rows all` mutates every check row (a row no must-fail test is about can only be a survivor).

The verdict of one mutant is against the base: one run of the unmutated Viper per case and mode.  Errors are compared by COUNT, per
(category, file, C line), the count being that of the reports the driver would print there (`map_errors`): the harness matches one `expect:`
line with one report, so two `expect:` lines at one line need two.  The base's counts must equal those of the test's `expect:` lines (and the
unmutated Viper of a `verified` case must verify), or the case is not mutated and is reported as an invalid base with both lists.

  survivor   as many reports as the base at every (category, file, C line): the test's `expect:` lines still pass, no twin notices the
             dropped or weakened row.  This is "a row no twin exercises" (record 0067 item 2, its gloss; the check's purpose).
  killed     fewer reports than the base somewhere, or the mutant verifies, or more somewhere (a new place included): the test would
             fail.  (A killed mutant says: some twin exercises this row.)  `kind` says which: `lost`, `verified`, `new`.
  invalid    Silicon did not give a clean verdict on the mutant (a parse or type error of the mutation, no verdict, a timeout): not counted.

NOTE for the reader of record 0067 item 2, whose sentence reads "a mutant that still reports the test's expected error is caught; a mutant that
verifies or loses an expected error is a survivor": that is the reverse of the gloss "a row no twin exercises".  This tool follows the gloss and
the purpose (a survivor is an unexercised row); `Result.kind` keeps the raw outcome so either reading is a one-line change (`SURVIVOR_KINDS`).

A STRONGER ROW.  `guard-true`, `amount-raised` and `bound-strengthened` make their row stronger, and `bound-moved` is not known to weaken it
(`STRENGTHENING`): a kill of one shows that the change is noticed, not that a test would notice the row dropped or weakened: in `--owed` such a kill
covers no group.  Their groups with a survivor stand in a section of their own, each explained only by a kill of a mutant that drops or weakens a row
of the same keyword and shape (`DROPS_OR_WEAKENS`), else unexplained.  The other classes (the covering classes) are the main section.

NEWNESS (record 0067 item 10).  A part owes a twin only for a (class, row shape) group that is NEW with the part and that no test kills.  The row shape is the
row's text with generated names and numbers folded (`shape`), cut to `--shape-width` characters (default 0: the whole row; the S55 tables cut it to 160, which can hide a different tail), keyed with
the class and the row's keyword.  `--new-vs <regen dir>` names the regeneration from BEFORE the part (the layout of scripts/regen_vpr.py: `.vpr` files below
it): a group whose shape occurs on some `assert`, `requires`, `ensures`, `invariant` or `exhale` line of any file there is old (listed in the tool's output as
old, owed to M4.8's list); the others are NEW.  A group is unkilled when a mutant of it survived and no result of the run kills a mutant of it that
drops or weakens the row (above).  `--owed FILE.md` writes the new,
unkilled groups (class, shape, survived mutants, tests, an example row with its test, Viper line and C line); `--from-results FILE.jsonl` (repeatable) reads
the results of earlier runs (`--out`) instead of running Silicon, the row text coming from the Result or from `--vpr-dir`.  A group of a bound class
also holds the changed comparison (a kill of `0 <= k` does not cover `k < n` of the same row).

NOT MEASURED.  A mutant without a verdict (`invalid`: a time or memory limit, or a text Silicon refuses) covers nothing: a group of which no mutant
has a verdict is listed as unexplained (a group of a strengthening class unless a kill explains it).  `--not-measured FILE` (repeatable, with `--owed`)
adds a runner's list of such mutants, one `test<TAB>class<TAB>Viper line<TAB>why` a line, for those the results do not hold; the row is read from
`--vpr-dir`, and one whose row cannot be read is listed by test and line.

Silicon is run with one prover thread (`--numberOfParallelVerifiers 1`) so that `--jobs` runs share the machine honestly, and `--exhaleMode=2` when the file it runs declares a predicate (record 0071 item 13; the harness's helper `silicon_exhale_args`); the CPU time of a run is
the user+system time of the java process tree that the harness waited for (`os.wait4`).  Exit status: 0, 2 for usage.
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import dataclasses
import json
import os
import random
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

_HERE = Path(__file__).resolve().parent
for _d in (_HERE, *_HERE.parents):
    if (_d / "scripts" / "run_tests.py").is_file():
        sys.path.insert(0, str(_d / "scripts"))  # the build copy of this file lives under build/; scripts/ is found upward
        break
sys.path.insert(0, str(_HERE))
import lint_mutate as lm  # noqa: E402  (the mutant record and `apply`: the generator's own)
import run_tests as rt  # noqa: E402  (the header reader and Silicon's output parser)

WALK_CLASSES = ("walk-giveback-dropped", "walk-giveback-moved", "walk-step-dropped", "walk-linkrow-dropped", "walk-wc-dropped")
FREEZE_CLASSES = ("freeze-dropped", "freeze-doubled", "freeze-moved", "freeze-exit-write")
CHAIN_COND_CLASSES = ("chain-cond-false", "chain-cond-dropped", "chain-cond-negated", "chain-cond-side")
CLASSES = ("assert-dropped", "exhale-dropped", "clause-dropped", "conjunct-dropped", "bound-widened", "bound-strengthened", "bound-moved", "amount-raised", "guard-true",
           "measure-dropped", *WALK_CLASSES, *FREEZE_CLASSES, *CHAIN_COND_CLASSES)
# the raw outcomes that make a mutant a survivor: the one place the record's two readings differ
SURVIVOR_KINDS = frozenset({"same"})
# the classes whose mutant does not drop or weaken its row (it strengthens it, or its direction is not known): their kills cover no group (`groups_of`)
STRENGTHENING = frozenset({"guard-true", "amount-raised", "bound-strengthened", "bound-moved"})
# the classes whose mutant drops or weakens a row: only a kill of one explains a group of `STRENGTHENING` (the walk, freeze and chain classes that move
# or repeat a statement are not among them)
DROPS_OR_WEAKENS = frozenset({"assert-dropped", "exhale-dropped", "clause-dropped", "conjunct-dropped", "bound-widened", "measure-dropped",
                              "walk-linkrow-dropped"})
# the classes of which one row holds more than one comparison's mutant: their group is keyed by the comparison too (`row_key`)
BOUND_CLASSES = frozenset({"bound-widened", "bound-strengthened", "bound-moved"})
COMPARED_RE = re.compile(r"`([^`]*)`")
# the class names an older tool wrote for the bound mutation (`effective_class`), each with what it is where the row does not say
OLD_BOUND_NAMES = {"bound-widened": "bound-widened", "guard-widened": "bound-strengthened"}
# JVM options of the mutation runs: a run is dominated by the JVM's own JIT and collector threads (11 CPU-s against 3 with these, measured on one test
# of the suite); no verdict depends on them.  `--plain-jvm` runs the harness's command line instead.
JVM_OPTS = ["-XX:TieredStopAtLevel=1", "-XX:+UseSerialGC"]
CHECK_LINE_RE = re.compile(r"^(\s*)(assert|requires|ensures|invariant) (.*)$")
INDEXED_PATH_RE = re.compile(r"\.(c23|c\+\+20)\.vpr$")
CMP_RE = re.compile(r"(?<![<=!>])(<=|<)(?![=>])")
NO_PERM_RE = re.compile(r"\b(perm|write|none|wildcard|acc|old|forall|exists)\b")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_$']*$")


# ----------------------------------------------------------------------------------------------------------------------
# the position map
# ----------------------------------------------------------------------------------------------------------------------

@dataclasses.dataclass(frozen=True)
class MapRow:
    vpr_line: int
    viper_id: str
    category: str
    file: str
    line: int
    reason: str  # the expected reason of a marked row (`assert.failed[insufficient.permission]`), else ""
    message: str = ""
    note: str = ""  # the eighth field, `<file>:<line>:<text>`, else ""


# the brackets a map row may carry, one id and one reason each (`src/driver/report.cpp`'s `marked_id_ok`; decision 0059 item 7, record 0077 item 12:
# a marked range row, and the two rows of a K2 walk's script `fold`); any other bracket is refused
MARKED_IDS = frozenset({("assert.failed", "insufficient.permission"), ("fold.failed", "assertion.false"), ("fold.failed", "insufficient.permission")})


def parse_map(text: str) -> list[MapRow]:
    """The rows of a position map (the driver's `parse_position_map`: 7 or 8 tab-separated fields; a malformed line is an error here)."""
    rows: list[MapRow] = []
    for n, raw in enumerate(text.split("\n"), start=1):
        if not raw:
            continue
        f = raw.split("\t")
        if len(f) not in (7, 8) or not (f[0].isdigit() and f[4].isdigit()):
            raise ValueError(f"the position map line {n} is malformed")
        viper_id, reason = f[1], ""
        if "[" in viper_id:
            viper_id, _, rest = viper_id.partition("[")
            reason = rest[:-1] if rest.endswith("]") else ""
            if (viper_id, reason) not in MARKED_IDS:
                raise ValueError(f"the position map line {n} has a malformed error id")
        category = f[2]
        if category == rt.FUNCTION_TYPE:
            # record 0076 item 5: the row's own category is in the message's brackets; with it a lost `function-type:leak` is not a
            # kept `function-type:precondition` at the same conversion
            row = rt.function_type_row(f[6])
            if row is None:
                raise ValueError(f"the position map line {n} is a `{category}` entry without its message grammar")
            category = f"{category}:{row}"
        # a header the test includes by a relative path is spelled `dir/../headers/h.h` in the map; an `expect:` line names it normalized
        file = os.path.normpath(f[3]) if f[3] else f[3]
        rows.append(MapRow(int(f[0]), viper_id, category, file, int(f[4]), reason, f[6], f[7] if len(f) == 8 else ""))
    return rows


def viper_id_of(message: str) -> str:
    """The Viper error id of one Silicon error message (the fixed text each error class starts with, run_tests.py's table)."""
    m = rt._POSITION_RE.search(message)
    text = (message[:m.start()] if m else message).strip()
    for regex, viper_id, _category in rt._ERROR_KINDS:
        if regex.fullmatch(text):
            return viper_id
    return "unknown"


Mapped = tuple[str, str, int]  # (category, file, C line); the file of the test's own errors is its path
Counts = collections.Counter  # of `Mapped`: the number of reports at each


def map_errors(errors: list[rt.ReportedError], rows: list[MapRow]) -> tuple[Counts, list[str]]:
    """How many reports the driver prints at each C line for Silicon's errors, and the problems (an error the map does not explain: the driver's refusal).  As the
    driver reads them: rows of one line and id that say the same thing are one; two marked rows of one line and id whose reasons differ are told apart by
    Silicon's reason (record 0077 item 12: the two rows of a K2 walk's `fold`); any other pair is refused.  Errors whose rows agree in category, file, C line,
    message and note are one report, whatever their Viper lines: the driver prints a report once (`std::unique` over `render_error`)."""
    reports: set[tuple[Mapped, str, str]] = set()
    problems: list[str] = []
    for e in errors:
        vid = viper_id_of(e.message)
        hits: list[MapRow] = []
        for r in rows:
            if r.vpr_line == e.line and r.viper_id == vid and not any(
                    (h.category, h.file, h.line, h.message, h.reason) == (r.category, r.file, r.line, r.message, r.reason) for h in hits):
                hits.append(r)
        if not hits:
            problems.append(f"unmapped {vid} at Viper line {e.line}")
            continue
        if len(hits) == 2 and hits[0].reason and hits[1].reason and hits[0].reason != hits[1].reason:
            hits = [h for h in hits if h.reason == e.reason]
            if not hits:
                problems.append(f"{vid} at Viper line {e.line} for the reason {e.reason!r}, which neither of the two rows on that line checks")
                continue
        elif len(hits) != 1:
            problems.append(f"the position map has several different entries for {vid} at Viper line {e.line}")
            continue
        reports.add(((hits[0].category, hits[0].file, hits[0].line), hits[0].message, hits[0].note))
    return Counts(where for where, _message, _note in reports), problems


# ----------------------------------------------------------------------------------------------------------------------
# mutants
# ----------------------------------------------------------------------------------------------------------------------

def top_level(s: str, op: str) -> list[int]:
    """The indices of every top-level occurrence of ` op ` in `s` (outside (), [], {})."""
    depth = 0
    at: list[int] = []
    for i, c in enumerate(s):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and s.startswith(f" {op} ", i):
            at.append(i)
    return at


def unwrap(s: str) -> str:
    """`s` without the parentheses that enclose all of it (as many layers as there are)."""
    s = s.strip()
    while s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            depth += c == "("
            depth -= c == ")"
            if depth == 0 and i < len(s) - 1:
                return s
        s = s[1:-1].strip()
    return s


def split_chain(s: str, op: str) -> list[str]:
    at = top_level(s, op)
    cuts = [-len(op) - 2] + at + [len(s)]
    return [s[a + len(op) + 2:b] for a, b in zip(cuts, cuts[1:])]


def operand_end(s: str, start: int) -> int:
    """The end of the operand that starts at `start`: before the next top-level `&&`, `||`, `==>` or an unmatched `)`."""
    depth = 0
    i = start
    while i < len(s):
        c = s[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            if depth == 0:
                return i
            depth -= 1
        elif depth == 0 and any(s.startswith(f" {o} ", i) for o in ("&&", "||", "==>", "<=>")):
            return i
        i += 1
    return len(s)


def operand_start(s: str, end: int) -> int:
    """The start of the operand that ends at `end` (before the nearest top-level `&&`, `||`, `==>` or unmatched `(` to its left)."""
    depth = 0
    i = end - 1
    while i >= 0:
        c = s[i]
        if c == "}" and depth == 0:
            return i + 1  # the end of a trigger set: the antecedent of a quantifier starts after it
        if c in ")]}":
            depth += 1
        elif c in "([{":
            if depth == 0:
                return i + 1
            depth -= 1
        elif depth == 0 and c == " " and any(s[max(0, i - len(o)):i] == o for o in ("&&", "||", "==>")):
            return i + 1
        i -= 1
    return 0


def quantifier_header(body: str) -> int:
    """The length of the `forall v: T :: { trigger } ...` header of a quantified row (0 for a row that is no quantifier): the guard follows it."""
    m = re.match(r"\s*forall .*? :: ", body)
    if m is None:
        return 0
    i = m.end()
    while i < len(body) and body[i] == "{":
        depth = 0
        while i < len(body):
            depth += body[i] == "{"
            depth -= body[i] == "}"
            i += 1
            if depth == 0:
                break
        while i < len(body) and body[i] == " ":
            i += 1
    return i


def matching(s: str, open_at: int) -> int:
    """The index of the bracket that closes the one at `open_at` (-1: none)."""
    depth = 0
    for i in range(open_at, len(s)):
        if s[i] in "([{":
            depth += 1
        elif s[i] in ")]}":
            depth -= 1
            if depth == 0:
                return i
    return -1


COMPARISONS = ("==", "!=", "<=", ">=", "<", ">")


def polarity(s: str, at: int) -> int:
    """How the row `s` moves when the comparison that starts at `at` is made easier to satisfy: 1, the row gets weaker (easier) with it; -1, stronger
    (the comparison stands under an odd number of `!` and guards of `==>`); 0, neither is known (under `<==>`, in a condition of `?:` that is
    not the emitted `(c ? 1 : 0) != 0`, in a compared or passed value): fail closed, a mutant there is not a weakening."""
    start = len(s) - len(s.lstrip())
    text, at = s.strip(), at - start
    if not 0 <= at < len(text):
        return 0

    def part(lo: int, hi: int, sign: int = 1) -> int:
        return sign * polarity(text[lo:hi], at - lo) if lo <= at < hi else 0

    qh = quantifier_header(text)
    if qh:
        return part(qh, len(text))
    q = top_level(text, "?")
    if q:
        first, depth = q[0], 0
        colons = sorted([(i, "?") for i in q[1:]] + [(i, ":") for i in top_level(text, ":")])
        for i, c in colons:
            if i < first:
                continue
            if c == ":" and depth == 0:
                return part(first + 3, i) if first + 3 <= at < i else part(i + 3, len(text))
            depth += 1 if c == "?" else -1
        return 0
    for op in ("<==>", "==>", "||", "&&"):
        cuts = top_level(text, op)
        if cuts:
            if op == "<==>":
                return 0
            if op == "==>":
                return part(0, cuts[0], -1) or part(cuts[0] + 5, len(text))
            bounds = [-len(op) - 2, *cuts, len(text)]
            return next((part(x + len(op) + 2, y) for x, y in zip(bounds, bounds[1:]) if x + len(op) + 2 <= at < y), 0)
    for op in COMPARISONS:
        cuts = top_level(text, op)
        if cuts:
            left, right = text[:cuts[0]], text[cuts[0] + len(op) + 2:]
            if cuts[0] + 1 == at:
                return 1
            if op in ("==", "!=") and right.strip() == "0" and at < cuts[0]:
                # the emitted boolean of a C condition: `(c ? 1 : 0) != 0` is `c`, `== 0` is `!c`
                inner = unwrap(left)
                marks = top_level(inner, "?")
                if marks and re.fullmatch(r" \? 1 : 0", inner[marks[0]:]):
                    offset = left.index(inner)
                    sign = 1 if op == "!=" else -1
                    return sign * polarity(inner[:marks[0]], at - offset) if at - offset < marks[0] else 0
            return 0
    if text.startswith("!"):
        return part(1, len(text), -1)
    if text.startswith("("):
        close = matching(text, 0)
        if close == len(text) - 1:
            return part(1, close)
    m = re.match(r"old(\[[A-Za-z0-9_]+\])?\(", text)
    if m and matching(text, m.end() - 1) == len(text) - 1:
        return part(m.end(), len(text) - 1)
    m = re.match(r"unfolding .*? in ", text)
    if m:
        return part(m.end(), len(text))
    return 0


# the class and the sentence of a mutant that makes one comparison easier to satisfy, by the polarity of where it stands
BOUND_CLASS = {1: ("bound-widened", "a weaker row"),
               -1: ("bound-strengthened", "a stronger row: it stands under `!` or in the guard of a `==>`"),
               0: ("bound-moved", "a row neither weaker nor stronger by reading")}


def body_variants(body: str, ind: str, kw: str) -> list[tuple[str, str, str]]:
    """(class, description, new line) for every textual mutation of the row `kw body` (one line of the emitted Viper)."""
    out: list[tuple[str, str, str]] = []

    def line(new_body: str) -> str:
        return f"{ind}{kw} {new_body}"

    # conjunct-dropped: the chain of the consequent (after the last top-level `==>`) or of the whole row
    qh = quantifier_header(body)
    arrows = [a for a in top_level(body, "==>") if a >= qh]
    head, tail = (body[:arrows[-1] + 5], body[arrows[-1] + 5:]) if arrows else ("", body)
    chain = split_chain(unwrap(tail), "&&")
    if len(chain) >= 2:
        for which, parts in (("first", chain[1:]), ("last", chain[:-1])):
            rest = " && ".join(parts)
            out.append(("conjunct-dropped", f"the {which} conjunct dropped", line(f"{head}{rest}" if head else rest)))
    # guard-true: the first top-level `==>`
    if arrows and body[qh:arrows[0]].strip() != "true":
        out.append(("guard-true", "the guard replaced by `true`", line(body[:qh] + "true ==> " + body[arrows[0] + 5:].lstrip())))
    # bound-widened: the first `<` and the first `<=` whose operands are no permission and no quantifier
    seen_ops: set[str] = set()
    for m in CMP_RE.finditer(body):
        if m.group(1) in seen_ops:
            continue  # the first `<` and the first `<=` of the row
        a, b = m.start(), m.end()
        right_end = operand_end(body, b)
        right = body[b:right_end].strip()
        left_start = operand_start(body, a)
        left = body[left_start:a].strip()
        if not right or NO_PERM_RE.search(right) or NO_PERM_RE.search(left):
            continue
        cls, strength = BOUND_CLASS[polarity(body, a)]
        out.append((cls, f"`{left} {m.group(1)} {right}`: the right operand raised by one ({strength})",
                    line(body[:b] + f" ({right} + 1)" + body[right_end:])))
        if m.group(1) == "<=" and IDENT_RE.match(right) and left:
            out.append((cls, f"`{left} <= {right}`: the left operand lowered by one ({strength})",
                        line(body[:left_start] + (" " if body[:left_start].endswith("}") else "") + f"({left} - 1) <= " + body[b:].lstrip())))
        seen_ops.add(m.group(1))
    # amount-raised: an explicit amount of an `acc(place, amount)` that is not `write`
    for m in re.finditer(r"acc\(", body):
        depth, i, comma = 1, m.end(), -1
        while i < len(body) and depth:
            c = body[i]
            depth += c == "("
            depth -= c == ")"
            if c == "," and depth == 1 and comma < 0:
                comma = i
            i += 1
        if comma > 0 and depth == 0:
            amount = body[comma + 1:i - 1].strip()
            if amount and amount != "write":
                out.append(("amount-raised", f"the amount `{amount}` of an `acc` raised to `write`",
                            line(body[:comma + 1] + " write" + body[i - 1:])))
                break
    return out


def check_rows(lines: list[str], rows: list[MapRow], expected_lines: set[tuple[str, int]] | None, test_file: str) -> list[int]:
    """The 1-based Viper lines of the check rows to mutate: a `requires`, `ensures`, `invariant` or `assert` line with a map entry whose
    category is not `internal`, and (when `expected_lines` is given) one that maps to a C line a test error is expected at."""
    by_line: dict[int, list[MapRow]] = {}
    for r in rows:
        by_line.setdefault(r.vpr_line, []).append(r)
    chosen: list[int] = []
    for n in sorted(by_line):
        if n > len(lines) or CHECK_LINE_RE.match(lines[n - 1]) is None:
            continue
        group = [r for r in by_line[n] if r.category != "internal"]
        if not group:
            continue
        if expected_lines is not None and not any((r.file or test_file, r.line) in expected_lines for r in group):
            continue
        chosen.append(n)
    return chosen


EXHALE_RE = re.compile(r"^\s*exhale ")
HEAD_RE = re.compile(r"^(method|function|domain|field|predicate)\b")


def exhale_rows(lines: list[str], targets: list[int]) -> list[int]:
    """The `exhale` statements to drop (class exhale-dropped, audit A3 finding 10).  An `exhale` statement carries no map entry (the check that
    follows it does), so it cannot be tied to a C line: they are the `exhale` lines of every method that holds a mutated check row (`targets`)."""
    spans: list[tuple[int, int]] = []
    start = None
    for n, line in enumerate(lines, start=1):
        if HEAD_RE.match(line):
            if start is not None:
                spans.append((start, n - 1))
            start = n if line.startswith("method") else None
    if start is not None:
        spans.append((start, len(lines)))
    chosen: list[int] = []
    for a, b in spans:
        if any(a <= t <= b for t in targets):
            chosen += [n for n in range(a, b + 1) if EXHALE_RE.match(lines[n - 1])]
    return chosen


DECREASES_RE = re.compile(r"^\s*decreases\s+(?!_\s*$)\S")
# the Viper line of a CALL of a generated method (`f_name__3(args)` or `t__2 := f_name__3(args)`): the line the termination check of a call is reported at
CALL_LINE_RE = re.compile(r"^\s*(?:[A-Za-z_][A-Za-z0-9_$']* := )?f_[A-Za-z0-9_]+\(")


def method_spans(lines: list[str]) -> list[tuple[int, int]]:
    """The 1-based (first, last) line of every `method` (up to the next top-level declaration)."""
    spans: list[tuple[int, int]] = []
    start = None
    for n, line in enumerate(lines, start=1):
        if HEAD_RE.match(line):
            if start is not None:
                spans.append((start, n - 1))
            start = n if line.startswith("method") else None
    if start is not None:
        spans.append((start, len(lines)))
    return spans


def measure_rows(lines: list[str], rows: list[MapRow], expected: Counts | None, test_file: str) -> list[int]:
    """The 1-based Viper lines of the method `decreases` clauses to drop (class measure-dropped, record 0073 item 10): the `decreases <measure>`
    lines of the HEAD of every method (before its body's `{`) that holds a map row of category `termination` AT A CALL (a Viper line that calls a
    generated method: a loop's termination row, on its `while` or `decreases` line, and a method's own measure row never select a method) and, when
    `expected` is given, that is one of the test's expected errors (a `termination` error at that C line).  A `decreases _` and a loop's
    `decreases` (after the `{`) are not clauses of a method's head."""
    spans = method_spans(lines)
    holders: set[int] = set()
    for r in rows:
        if r.category != "termination" or r.vpr_line > len(lines) or CALL_LINE_RE.match(lines[r.vpr_line - 1]) is None:
            continue
        if expected is not None and (r.category, r.file or test_file, r.line) not in expected:
            continue
        for i, (a, b) in enumerate(spans):
            if a <= r.vpr_line <= b:
                holders.add(i)
    chosen: list[int] = []
    for i in sorted(holders):
        a, b = spans[i]
        for n in range(a, b + 1):
            if lines[n - 1].startswith("{"):
                break
            if DECREASES_RE.match(lines[n - 1]):
                chosen.append(n)
    return chosen


def unselected_terminations(lines: list[str], rows: list[MapRow], expected: Counts, test_file: str, measures: list[int] | None) -> list[str]:
    """The expected `termination` errors AT A CALL of a test that no `measure-dropped` mutant covers (no method head with a `decreases` holds the call):
    a silent gap otherwise.  Empty when the class selected a clause; a termination error expected at a loop is not a call and is not listed."""
    if measures:
        return []
    at_call = {(r.category, r.file or test_file, r.line) for r in rows
               if r.category == "termination" and r.vpr_line <= len(lines) and CALL_LINE_RE.match(lines[r.vpr_line - 1])}
    return [f"termination@L{n}" for c, f, n in sorted(expected) if (c, f, n) in at_call]


def say_unselected(case: "Case", measures: list[int] | None) -> None:
    gaps = unselected_terminations(case.lines, case.rows, case.expected, case.test, measures)
    if gaps:
        print(f"no measure-dropped mutant for {case.test}: it expects {', '.join(gaps)} at a call and no method head holds a `decreases` for it", file=sys.stderr)


# ----------------------------------------------------------------------------------------------------------------------
# a kept walk's text (record 0077; lower.cpp's shapes): positive identification
# ----------------------------------------------------------------------------------------------------------------------

# the guard of a give-back: it names the wand from the cursor where the walk was left to where it began, over one wrapper.  A side of a wand is the wrapper
# alone, or in brackets with the conditions of the walk's `CERASTES_KEEPS` behind it (K2); the guard of K2's give-back asks for the cursor's instance too
GIVEBACK_RE = re.compile(r"^\s*if \(.*\bperm\(\(?acc\(PW_(\w+)\(w_c_(\d+)\), write\).*--\* \(?acc\(PW_\1\(w_h_\2\), write\).*\) > none\b.*\) \{$")
STEP_RE = re.compile(r"^\s*if \([A-Za-z_]\w* != w_p_(\d+)\) \{$")
LINK_ROW_RE = re.compile(r"^\s*assert \(w_p_(\d+) != null\) && \(")
# K2 (record 0077 item 11): behind a step, the ghosts of the clause take the values of the next wand, before a jump records the cursor
GHOST_UPDATE_RE = re.compile(r"^\s*w_g(\d+)_(\d+) := w_n\1_\2$")
LEFT_AT_RE = re.compile(r"^\s*w_c_(\d+) := (?!null$)[A-Za-z_]\w*$")
GOTO_RE = re.compile(r"^\s*goto (\w+)$")
LABEL_RE = re.compile(r"^\s*label (\w+)$")
ENTRY_RE = re.compile(r"^\s*package \(?acc\(PW_(\w+)\(\w+\), write\).*--\* \(?acc\(PW_\1\(w_h_(\d+)\), write\)")


@dataclasses.dataclass
class MoveMutant(lm.Mutant):
    """A block (1-based, inclusive) moved behind a later line; the position map moves with it."""
    move: tuple[int, int, int] = (0, 0, 0)  # first, last, behind


def code_of(line: str) -> str:
    return re.sub(r"\s*//.*$", "", line).rstrip()


def block_end(code: list[str], start: int, depth: int = 0) -> int:
    """The index of the line that closes the braces opened from line `start` on (`depth` braces already open before it)."""
    for i in range(start, len(code)):
        depth += code[i].count("{") - code[i].count("}")
        if depth <= 0:
            return i
    return len(code) - 1


def next_code(code: list[str], i: int) -> int | None:
    return next((j for j in range(i + 1, len(code)) if code[j].strip()), None)


def previous_code(code: list[str], i: int) -> int | None:
    return next((j for j in range(i - 1, -1, -1) if code[j].strip()), None)


def landing_jumps(code: list[str], at: int) -> list[int]:
    """The indices of the `goto`s to the `return` landing that the line `at` stands in: the nearest `label`, `goto` or `while` line above it is a
    `label l_ret...`.  Empty where it stands in none."""
    for i in range(at - 1, -1, -1):
        text = code[i].strip()
        if text.startswith(("label ", "goto ", "while ")):
            if not text.startswith("label l_ret"):
                return []
            return [g for g, c in enumerate(code) if c.strip() == f"goto {text.split()[1]}"]
    return []


@dataclasses.dataclass
class Walks:
    walks: set[str]  # the numbers of the walks of the text (their entry `package`)
    givebacks: list[tuple[str, int, int]]  # (number, first index, last index)
    steps: list[tuple[str, int, int]]
    link_rows: list[int]
    left_at: list[int]  # the `w_c := v` of a jump whose label does not say it again

    def live_steps(self, code: list[str]) -> list[tuple[str, int, int]]:
        """The steps that can run: the guard `v != w_p_N` is false where no line assigns `v` since `w_p_N := v` (no path does, then).  For a step
        in a `return`'s landing the lines up to each jump to that landing count, not up to the step; a jump from before `w_p_N := v` keeps it."""
        out: list[tuple[str, int, int]] = []
        for number, a, b in self.steps:
            cursor = code[a].strip()[len("if ("):].split(" ", 1)[0]
            top = next((i for i in range(a - 1, -1, -1) if code[i].strip() == f"w_p_{number} := {cursor}"), None)
            if top is None:
                out.append((number, a, b))
                continue
            ends = landing_jumps(code, a) or [a]
            if any(g < top or any(code[i].strip().startswith(f"{cursor} := ") for i in range(top, g)) for g in ends):
                out.append((number, a, b))
        return out


def walk_shapes(lines: list[str]) -> Walks:
    code = [code_of(x) for x in lines]
    out = Walks(set(), [], [], [], [])
    for i, c in enumerate(code):
        if m := ENTRY_RE.match(c):
            if not c.endswith("{"):
                out.walks.add(m.group(2))
        if m := GIVEBACK_RE.match(c):
            end = block_end(code, i)
            body = [x.strip() for x in code[i:end]]
            number = m.group(2)
            if any(x.startswith(("apply acc(PW_", "apply (acc(PW_")) for x in body) and any(x.startswith("unfold acc(PW_") and f"(w_h_{number})" in x for x in body):
                out.givebacks.append((number, i, end))
        if m := STEP_RE.match(c):
            end = block_end(code, i)
            if any(x.strip().startswith(("package acc(PW_", "package (acc(PW_")) for x in code[i:end]):
                out.steps.append((m.group(1), i, end))
    for number, a, b in out.live_steps(code):
        out.link_rows += [k for k in range(a + 1, b) if (m := LINK_ROW_RE.match(code[k])) and m.group(1) == number]
    step_ends = {b for _n, _a, b in out.steps}
    labels = {m.group(1): i for i, c in enumerate(code) if (m := LABEL_RE.match(c))}
    for i, c in enumerate(code):
        if LEFT_AT_RE.match(c) is None:
            continue
        before = previous_code(code, i)
        while before is not None and GHOST_UPDATE_RE.match(code[before]):
            before = previous_code(code, before)
        if before not in step_ends:
            continue
        j = next_code(code, i)
        m = GOTO_RE.match(code[j]) if j is not None else None
        if m is None:
            continue
        target = labels.get(m.group(1))
        behind = next_code(code, target) if target is not None else None
        if behind is not None and code[behind].strip() == c.strip():
            continue  # the label says it again: the mutant would be the same program
        out.left_at.append(i)
    return out


def moved_behind(code: list[str], end: int, start: int | None = None) -> int | None:
    """The index of the line behind which a block that ends at `end` goes: the end of the next statement of its method, or of the block that the
    block at `end` is the last statement of; None where there is no such place (the method ends, or a `goto` follows: the block would be dead)."""
    block = "\n".join(code[start:end + 1]) if start is not None else None

    def says_nothing(line: str) -> bool:
        if re.match(r"^\s*(label|var) ", line):
            return True
        m = re.match(r"^\s*([A-Za-z_]\w*) := (true|false|null|-?\d+|[A-Za-z_]\w*)$", line)
        return m is not None and block is not None and re.search(rf"\b{m.group(1)}\b", block) is None

    j = next_code(code, end)
    while j is not None and says_nothing(code[j]):
        j = next_code(code, j)
    if j is None or GOTO_RE.match(code[j]):
        return None
    text = code[j].strip()
    if text.startswith("}"):
        if code[j] == "}":
            return None  # the method's own brace
        return block_end(code, j + 1, 1) if text.endswith("{") else j
    if text.startswith("while "):
        opening = next((k for k in range(j, len(code)) if code[k].strip() == "{"), None)
        return None if opening is None else block_end(code, opening)
    return block_end(code, j) if code[j].count("{") > code[j].count("}") else j


def walk_mutants(lines: list[str], classes: frozenset[str], positive: bool) -> list[lm.Mutant]:
    shapes = walk_shapes(lines)
    code = [code_of(x) for x in lines]
    out: list[lm.Mutant] = []

    def block(a: int, b: int) -> set[int]:
        return set(range(a + 1, b + 2))

    if "walk-giveback-dropped" in classes:
        for _n, a, b in shapes.givebacks:
            out.append(lm.Mutant("walk-giveback-dropped", a + 1, f"line {a + 1}: the give-back's block dropped", drops=block(a, b)))
    if "walk-giveback-moved" in classes:
        for _n, a, b in shapes.givebacks:
            behind = moved_behind(code, b, a)
            if behind is not None:
                out.append(MoveMutant("walk-giveback-moved", a + 1, f"line {a + 1}: the give-back's block moved behind line {behind + 1}",
                                      move=(a + 1, b + 1, behind + 1)))
    if "walk-step-dropped" in classes:
        for _n, a, b in shapes.live_steps(code):
            out.append(lm.Mutant("walk-step-dropped", a + 1, f"line {a + 1}: the step's `if` dropped", drops=block(a, b)))
    if "walk-linkrow-dropped" in classes and not positive:
        for k in shapes.link_rows:
            out.append(lm.Mutant("walk-linkrow-dropped", k + 1, f"line {k + 1}: the link row dropped", drops={k + 1}))
    if "walk-wc-dropped" in classes:
        for k in shapes.left_at:
            out.append(lm.Mutant("walk-wc-dropped", k + 1, f"line {k + 1}: the cursor where the walk is left not recorded at the jump", drops={k + 1}))
    return out


def unmutated_walks(lines: list[str], classes: frozenset[str]) -> list[str]:
    """The walks of a text for which no give-back or no step is identified, though the class is asked for: a silent gap otherwise."""
    shapes = walk_shapes(lines)
    out: list[str] = []
    for cls, found in (("walk-giveback-dropped", shapes.givebacks), ("walk-step-dropped", shapes.steps)):
        if cls in classes:
            out += [f"walk {n}: no {cls} mutant" for n in sorted(shapes.walks - {x[0] for x in found})]
    return out


# ----------------------------------------------------------------------------------------------------------------------
# a freeze's text (record 0078 item 2; lower.cpp's `freeze`): positive identification
# ----------------------------------------------------------------------------------------------------------------------

FREEZE_SCALAR_RE = re.compile(r"^\s*exhale acc\((?P<place>.+)\.v_(?P<type>\w+), write / 2\) && acc\((?P=place)\.d_(?P=type), write / 2\)$")
# the freeze of an array's elements: `fz_arr_` of a scalar array, `fz_sarr_` and `fz_carr_` of an array of structures (the last one a `const` member's, record 0078 item 10)
FREEZE_ARRAY_RE = re.compile(r"^\s*(?P<method>fz_(?P<kind>arr|sarr|carr)_\w+)\((?P<array>\w+), \d+\)$")
# a freeze method's head, and the leaves of an element that its `ensures` give back at the half: `, F), 0)` behind the element's `k`
FREEZE_METHOD_RE = re.compile(r"^method (?P<method>fz_(?:sarr|carr)_\w+)\(")
FREEZE_LEAF_RE = re.compile(r"^\s*ensures forall k\d*: Int :: .* ==> acc\(loc\(member\(loc\(block_of\(r\), k\d*\)(?P<leaf>, .*\))\.v_\w+, write / 2\)$")
# the exit rows of a frozen local: a scalar leaf's (with or without the liveness conjunct) and an array leaf's
EXIT_SCALAR_RE = re.compile(r"^\s*assert !\(+perm\((?P<place>.+?)\.v_\w+\) != \(write / 2\)\)")
EXIT_ARRAY_RE = re.compile(r"^\s*assert perm\(loc\(block_of\((?P<array>[tv]_\w+)\), 0\)\.v_\w+\) == \(write / 2\)$")
# the exit row of an array of structures at the half, under a `forall` over the elements: one for each `const` leaf
EXIT_ELEMENTS_RE = re.compile(r"^\s*assert forall k\d*: Int :: .* ==> \(perm\(loc\(member\(loc\(block_of\((?P<array>[tv]_\w+)\), k\d*\), \w+\), 0\)\.v_\w+\) == \(write / 2\)\)$")
ASSIGNED_RE = re.compile(r"^\s*(?P<name>(?:t|fz)__\d+) := (?P<place>loc\(.*\))$")
STORE_RE = re.compile(r"^\s*(?P<place>.+?)\.v_\w+ := ")


@dataclasses.dataclass
class Freeze:
    line: int  # 1-based
    store: int | None  # the last store into the frozen place before the freeze, in its method


@dataclasses.dataclass
class Freezes:
    freezes: list[Freeze]
    exits: list[int]  # 1-based lines of the exit rows at the half


def behind_a_jump(code: list[str], i: int) -> bool:
    """Whether the line at index `i` is dead: a `goto` stands before it with no `label` and no brace between (the block's end behind a `return`, say)."""
    for k in range(i - 1, -1, -1):
        text = code[k].strip()
        if text.startswith("goto "):
            return True
        if text.startswith(("label ", "if ", "while ")) or text.startswith(("{", "}")):
            return False
    return False


def frozen_leaves(code: list[str]) -> dict[str, set[str]]:
    """For each freeze method of an array of structures the places of an element it freezes, as their text behind the element: a store into another leaf is no store into a frozen place."""
    out: dict[str, set[str]] = {}
    method = None
    for line in code:
        if line.startswith("method ") or line == "{":
            m = FREEZE_METHOD_RE.match(line)
            method = m.group("method") if m else None
        elif method and (m := FREEZE_LEAF_RE.match(line)):
            out.setdefault(method, set()).add(m.group("leaf"))
    return out


def freeze_shapes(lines: list[str]) -> Freezes:
    """The freezes of a text and the exit rows of the frozen places, method by method.  A temporary (`t__N`, `fz__N`) is read as the place last
    assigned to it; an array's elements are the places below the array's `block_of`, or below the base of the temporary's own `loc`."""
    out = Freezes([], [])
    code = [code_of(x) for x in lines]
    leaves = frozen_leaves(code)
    for a, b in method_spans(code):
        names: dict[str, str] = {}
        stores: list[tuple[int, str]] = []  # (line, resolved place)
        places: set[str] = set()
        arrays: set[str] = set()

        def resolve(place: str) -> str:
            return names.get(place, place)

        for n in range(a, b + 1):
            line = code[n - 1]
            if m := ASSIGNED_RE.match(line):
                names[m.group("name")] = m.group("place")
            if m := STORE_RE.match(line):
                stores.append((n, resolve(m.group("place"))))
            if m := FREEZE_SCALAR_RE.match(line):
                place = m.group("place")
                places.add(place)
                out.freezes.append(Freeze(n, next((s for s, at in reversed(stores) if at == place), None)))
            elif m := FREEZE_ARRAY_RE.match(line):
                array = m.group("array")
                arrays.add(array)
                base = names.get(array)
                prefix = base.rsplit(", ", 1)[0] + ", " if base else f"loc(block_of({array}), "
                if m.group("kind") != "arr":
                    prefix = "loc(member(" + prefix  # an element of an array of structures is stored leaf by leaf
                ends = tuple(leaves.get(m.group("method"), ()))
                out.freezes.append(Freeze(n, next((s for s, at in reversed(stores) if at.startswith(prefix) and (not ends or at.endswith(ends))), None)))
        for n in range(a, b + 1):
            line = code[n - 1]
            if behind_a_jump(code, n - 1):
                continue  # no run reaches it: the mutant would be the same program
            if (m := EXIT_SCALAR_RE.match(line)) and m.group("place") in places:
                out.exits.append(n)
            elif (m := EXIT_ARRAY_RE.match(line) or EXIT_ELEMENTS_RE.match(line)) and arrays and (m.group("array") in arrays or m.group("array").startswith("t__")):
                out.exits.append(n)
    return out


def freeze_mutants(lines: list[str], classes: frozenset[str]) -> list[lm.Mutant]:
    shapes = freeze_shapes(lines)
    out: list[lm.Mutant] = []
    for f in shapes.freezes:
        n = f.line
        if "freeze-dropped" in classes:
            out.append(lm.Mutant("freeze-dropped", n, f"line {n}: the freeze dropped", drops={n}))
        if "freeze-doubled" in classes:
            out.append(lm.Mutant("freeze-doubled", n, f"line {n}: the freeze twice", edits={n: f"{code_of(lines[n - 1])}; {code_of(lines[n - 1]).strip()}"}))
        if "freeze-moved" in classes and f.store is not None:
            out.append(MoveMutant("freeze-moved", n, f"line {n}: the freeze in front of the store at line {f.store}", move=(f.store, n - 1, n)))
    if "freeze-exit-write" in classes:
        for n in shapes.exits:
            out.append(lm.Mutant("freeze-exit-write", n, f"line {n}: the exit row states `write`",
                                 edits={n: lines[n - 1].replace("(write / 2)", "write")}))
    return out


def chain_conditions(lines: list[str]) -> list[tuple[int, str, str]]:
    """(1-based head line, `C`, the head without it) of each chain's block whose head holds a condition of record 0073 item 19, read with the lint's own
    readers (positive identification: a block whose head is not the lint's form has no condition)."""
    out: list[tuple[int, str, str]] = []
    for n, m, _conds in lm.chain_blocks(lines, 1, len(lines)):
        ind = m.group("ind")[:-2]
        cond, bare = lm.chain_condition_split(lines[n - 1], ind, m.group("v"))
        if cond:
            out.append((n, cond, f"{ind}if ({bare}) {{"))
    return out


def merged_sides(cond: str) -> list[str]:
    """The sides of a condition printed as `(C1 || C2)`, grouped to the left as the encoder builds a merge of places; [`cond`] where it is no `||`.  A source
    `||` on that left spine is split too: dropping one of its sides strengthens `C` in the same way."""
    if not (cond.startswith("(") and cond.endswith(")")):
        return [cond]
    depth = 0
    for i, ch in enumerate(cond):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif depth == 1 and cond.startswith(" || ", i):
            return merged_sides(cond[1:i]) + [cond[i + 4:-1]]
    return [cond]


def without_side(sides: list[str], drop: int) -> str:
    rest = sides[:drop] + sides[drop + 1:]
    out = rest[0]
    for side in rest[1:]:
        out = f"({out} || {side})"
    return out


def chain_condition_mutants(lines: list[str], classes: frozenset[str]) -> list[lm.Mutant]:
    out: list[lm.Mutant] = []
    for n, cond, bare in chain_conditions(lines):
        head = lines[n - 1]
        for cls, desc, new in (("chain-cond-false", "the condition `false`", head.replace(f"{cond} && (", "false && (", 1)),
                               ("chain-cond-dropped", "the condition dropped", bare),
                               ("chain-cond-negated", "the condition negated", head.replace(f"{cond} && (", f"(!{cond}) && (", 1))):
            if cls in classes and new != head:
                out.append(lm.Mutant(cls, n, f"line {n}: {desc}", edits={n: new}))
        sides = merged_sides(cond)
        if "chain-cond-side" in classes and len(sides) > 1:
            for i in range(len(sides)):
                new = head.replace(f"{cond} && (", f"{without_side(sides, i)} && (", 1)
                out.append(lm.Mutant("chain-cond-side", n, f"line {n}: side {i + 1} of the merged condition dropped", edits={n: new}))
    return out


def apply_mutant(lines: list[str], map_text: str, mut: lm.Mutant) -> tuple[str, str]:
    """`lm.apply`, and for a `MoveMutant` the block and the map entries of its lines moved together."""
    if not isinstance(mut, MoveMutant):
        return lm.apply(lines, map_text, mut)
    first, last, behind = mut.move
    assert first <= last < behind <= len(lines)
    new = lines[:first - 1] + lines[last:behind] + lines[first - 1:last] + lines[behind:]
    entries: list[str] = []
    for e in map_text.split("\n"):
        f = e.split("\t")
        if f[0].isdigit():
            n = int(f[0])
            if first <= n <= last:
                n += behind - last
            elif last < n <= behind:
                n -= last - first + 1
            e = "\t".join([str(n), *f[1:]])
        entries.append(e)
    return "\n".join(new), "\n".join(entries)


def generate(lines: list[str], targets: list[int], classes: frozenset[str] = frozenset(CLASSES), exhales: list[int] | None = None,
             measures: list[int] | None = None, positive: bool = False) -> list[lm.Mutant]:
    """Every mutant of the classes for the rows `targets` (and the `exhales` statements dropped, and the `measures` clauses dropped), in a
    deterministic order; a mutant whose text equals the original is left out."""
    out: list[lm.Mutant] = []
    if "measure-dropped" in classes:
        for n in measures or []:
            out.append(lm.Mutant("measure-dropped", n, f"line {n}: the method's `decreases` clause dropped", drops={n}))
    if "exhale-dropped" in classes:
        for n in (exhale_rows(lines, targets) if exhales is None else exhales):
            out.append(lm.Mutant("exhale-dropped", n, f"line {n}: the `exhale` statement dropped", drops={n}))
    for n in targets:
        m = CHECK_LINE_RE.match(lines[n - 1])
        if m is None:
            continue
        ind, kw, body = m.groups()
        if kw == "assert" and "assert-dropped" in classes:
            out.append(lm.Mutant("assert-dropped", n, f"line {n}: the `assert` row dropped", drops={n}))
        if kw in ("requires", "ensures", "invariant") and "clause-dropped" in classes:
            out.append(lm.Mutant("clause-dropped", n, f"line {n}: the `{kw}` row dropped", drops={n}))
        for cls, desc, new in body_variants(body, ind, kw):
            if cls in classes and new != lines[n - 1]:
                out.append(lm.Mutant(cls, n, f"line {n}: {desc}", edits={n: new}))
    return out + walk_mutants(lines, classes, positive) + freeze_mutants(lines, classes) + chain_condition_mutants(lines, classes)


def sample(muts: list[lm.Mutant], per_class: int, rng: random.Random) -> list[lm.Mutant]:
    """At most `per_class` mutants of each class (a seeded choice), in the original order."""
    if per_class <= 0:
        return muts
    keep: set[int] = set()
    for cls in sorted({m.cls for m in muts}):
        idx = [i for i, m in enumerate(muts) if m.cls == cls]
        keep.update(rng.sample(idx, min(per_class, len(idx))))
    return [m for i, m in enumerate(muts) if i in keep]


# ----------------------------------------------------------------------------------------------------------------------
# Silicon
# ----------------------------------------------------------------------------------------------------------------------

@dataclasses.dataclass
class Run:
    verified: bool
    errors: list[rt.ReportedError]
    problem: str | None  # not a clean verdict
    cpu: float
    wall: float


def silicon_env() -> dict[str, str]:
    env = dict(os.environ)
    for key in ("CERASTES_JAVA", "SILICON_JAR", "Z3_EXE"):
        if key not in env:
            raise SystemExit(f"{key} is not set: `. build/env.sh` first")
    return env


def run_silicon(path: Path, env: dict[str, str], timeout: int = 300, jvm_opts: list[str] | None = None) -> Run:
    """One Silicon run on `path` (the harness's command line with one prover thread, and `--exhaleMode=2` when the file declares a predicate: record 0071 item 13, the same helper); the CPU is the process tree's user+system time."""
    cmd = [env["CERASTES_JAVA"], *(JVM_OPTS if jvm_opts is None else jvm_opts), "-Xss128m", "-jar", env["SILICON_JAR"], "--z3Exe", env["Z3_EXE"], "--numberOfErrorsToReport", "0",
           "--numberOfParallelVerifiers", "1", *rt.silicon_exhale_args(path), str(path)]
    t0 = time.monotonic()
    with tempfile.TemporaryFile() as out:
        # Silicon starts in a session of its own, so that nothing it starts (z3) can outlive the run: the whole tree is killed at the timeout
        # (`rt.kill_process_tree`) and the rest of its session after Silicon exits (`reaped`), before the output is read; a plain `proc.kill` left an orphaned z3 behind.
        proc = rt.start_tracked(cmd, stdout=out, stderr=subprocess.STDOUT, env=env)  # a signal to the harness kills its group (`rt.stop_everything`)
        timer = threading.Timer(timeout, rt.kill_process_tree, args=(proc.pid,))
        timer.start()
        try:
            _pid, status, usage = os.wait4(proc.pid, 0)
        except BaseException:
            timer.cancel()
            rt.kill_process_tree(proc.pid)
            rt.wait4_bounded(proc.pid)
            raise
        finally:
            timer.cancel()
            rt.untrack_group(proc.pid)
        rt.kill_process_tree(proc.pid, reaped=True)
        proc.returncode = os.waitstatus_to_exitcode(status)
        timed_out = proc.returncode == -signal.SIGKILL
        out.seek(0)
        text = out.read().decode("utf-8", "surrogateescape")
    wall = time.monotonic() - t0
    cpu = usage.ru_utime + usage.ru_stime
    if timed_out:
        return Run(False, [], f"timed out after {timeout}s", cpu, wall)
    wall = time.monotonic() - t0
    result = rt.parse_silicon_output(text, proc.returncode)
    return Run(result.verified, result.errors, result.problem, cpu, wall)


# ----------------------------------------------------------------------------------------------------------------------
# verdicts
# ----------------------------------------------------------------------------------------------------------------------

@dataclasses.dataclass
class Result:
    test: str
    mode: str
    cls: str
    line: int
    desc: str
    kind: str  # same | lost | verified | new | invalid
    cpu: float
    wall: float
    detail: str = ""
    row: str = ""  # the Viper row the mutant changed (stripped); empty in older result files: `row_of` then reads it from the kept Viper

    @property
    def verdict(self) -> str:
        return "invalid" if self.kind == "invalid" else ("survivor" if self.kind in SURVIVOR_KINDS else "killed")


def changed(keys: Counts, base: Counts, mapped: Counts) -> str:
    """`category@Ln` for each of `keys`, with the base's count and the mutant's where one of them is above one."""
    return ", ".join(f"{k[0]}@L{k[2]}" + (f" ({base[k]} -> {mapped[k]})" if max(base[k], mapped[k]) > 1 else "") for k in sorted(keys))


def judge(base: Counts, run: Run, rows: list[MapRow]) -> tuple[str, str]:
    """(kind, detail) of a mutant's run against the base's counts of mapped errors."""
    base = Counts(base)  # a set of places: one report at each
    if run.problem and not run.errors:
        return "invalid", run.problem
    if run.verified:
        # a `verified` case (a walk positive) has no expected error to lose: the mutant that still verifies is its survivor
        return ("verified", "the mutant verifies") if base else ("same", "")
    mapped, problems = map_errors(run.errors, rows)
    if problems and not mapped:
        # an error the map does not explain: Silicon rejected the mutation (a type error has no id) or reports at a line the map lacks
        if all(p.startswith("unmapped unknown") for p in problems):
            return "invalid", "; ".join(problems)
    lost = base - mapped
    extra = mapped - base
    if problems:
        extra[("unmapped", "?", 0)] += 1
    if not lost and not extra:
        return "same", ""
    if lost:
        return "lost", "lost " + changed(lost, base, mapped)
    return "new", "new " + changed(extra, base, mapped)


def judge_measure(base: Counts, run: Run, rows: list[MapRow]) -> tuple[str, str]:
    """(kind, detail) of a `measure-dropped` mutant: it is KILLED only when an expected `termination` error is LOST (the mutant verifies, or
    Silicon reports fewer `termination` errors at a line than the base did); an extra error, or the loss of an error of another category, with every
    expected termination error kept, is a survivor (kind `same`: the twin does not exercise the clause)."""
    base = Counts(base)
    kind, detail = judge(base, run, rows)
    if kind in ("invalid", "verified"):
        return kind, detail
    mapped, _problems = map_errors(run.errors, rows)
    lost = Counts({k: n for k, n in (base - mapped).items() if k[0] == "termination"})
    if lost:
        return "lost", "lost " + changed(lost, base, mapped)
    return "same", "every expected termination error is kept" + (f" ({detail})" if detail else "")


def expected_mapped(exp: rt.Expectation, test_path: str) -> Counts:
    """The reports the test's `expect:` lines ask for: one for each line, two lines of one category at one line are two.  A listed
    `internal-note` line is an `internal` report of the base run at its line of the test (decision 0088 item 2c)."""
    return Counts([(f"{e.category}:{e.reason}" if e.category == rt.FUNCTION_TYPE else e.category, e.file or test_path, e.line)
                   for e in exp.errors] + [("internal", test_path, n.line) for n in exp.internal_notes])


@dataclasses.dataclass
class Case:
    test: str  # repository-relative path
    mode: str
    lines: list[str]
    map_text: str
    rows: list[MapRow]
    expected: Counts


def load_case(test: Path, vpr_dir: Path, classes: frozenset[str] = frozenset(CLASSES)) -> Case | str:
    """The case of one test (or why there is none: a skipped test is named, never silently dropped).  A `verified` test is a case only for the
    walk, freeze and chain-condition classes and only where a kept Viper of it holds a walk, a freeze or a condition of an asked class."""
    exp = rt.read_header(test)
    if isinstance(exp, rt.HeaderError):
        return f"header error: {exp}"
    positive = exp.kind == "verified" and bool(classes & set(WALK_CLASSES + FREEZE_CLASSES + CHAIN_COND_CLASSES))
    if exp.kind != "error" and not positive:
        return f"expect: {exp.kind}"
    rel = rt.rel(test)
    for mode in exp.modes:
        base = vpr_dir / f"{rel}.{mode}.vpr"
        if base.is_file() and Path(str(base) + ".map").is_file():
            text = base.read_text()
            map_text = Path(str(base) + ".map").read_text()
            if positive and not (classes & set(WALK_CLASSES) and walk_shapes(text.split("\n")).walks
                                 or classes & set(FREEZE_CLASSES) and freeze_shapes(text.split("\n")).freezes
                                 or classes & set(CHAIN_COND_CLASSES) and chain_conditions(text.split("\n"))):
                return "expect: verified, and its Viper holds no kept walk, no freeze and no chain condition"
            return Case(rel, mode, text.split("\n"), map_text, parse_map(map_text), Counts() if positive else expected_mapped(exp, rel))
    return "no kept Viper for any mode"


def row_targets(case: Case, classes: frozenset[str], rows_mode: str) -> tuple[list[int], list[int] | None]:
    """The check rows and method measures to mutate: none for a `verified` case (dropping a row of a verifying program shows nothing)."""
    if not case.expected:
        return [], None
    # a note's line is not a line the test expects an error at: its `internal` row is never mutated, and no other row is for it
    expected_lines = {(f, n) for c, f, n in case.expected if c != "internal"}
    targets = check_rows(case.lines, case.rows, expected_lines if rows_mode == "expected" else None, case.test)
    measures = measure_rows(case.lines, case.rows, case.expected if rows_mode == "expected" else None, case.test) if "measure-dropped" in classes else None
    if measures is not None:
        say_unselected(case, measures)
    return targets, measures


def say_unwalked(case: Case, classes: frozenset[str]) -> None:
    for gap in unmutated_walks(case.lines, classes):
        print(f"{gap} identified for {case.test}", file=sys.stderr)


def mutate_case(case: Case, env: dict[str, str], work: Path, classes: frozenset[str], rows_mode: str, per_class: int, seed: int,
                jobs: int, limit: int = 0, jvm_opts: list[str] | None = None) -> tuple[list[Result], Result | None]:
    """Run the base and the mutants of one case.  The second result is a `base-differs` marker (the unmutated Viper does not give as many
    reports at each place as the test expects, or that of a `verified` case does not verify: no mutant is run)."""
    work.mkdir(parents=True, exist_ok=True)
    base_path = work / "base.vpr"
    base_path.write_text("\n".join(case.lines))
    base_run = run_silicon(base_path, env, jvm_opts=jvm_opts)
    base_mapped, base_problems = map_errors(base_run.errors, case.rows)
    expected = Counts(case.expected)
    if base_run.problem or base_problems or base_mapped != expected or not (expected or base_run.verified):
        why = base_run.problem or ("; ".join(base_problems) if base_problems else
                                   f"base {sorted(base_mapped.elements())} != expected {sorted(expected.elements())}"
                                   if base_mapped != expected else "expect: verified, and the unmutated Viper does not verify")
        return [], Result(case.test, case.mode, "base", 0, "the unmutated Viper", "invalid", base_run.cpu, base_run.wall, why)
    targets, measures = row_targets(case, classes, rows_mode)
    say_unwalked(case, classes)
    muts = generate(case.lines, targets, classes, measures=measures, positive=not case.expected)
    muts = sample(muts, per_class, random.Random(f"{seed}:{case.test}"))
    if limit:
        muts = muts[:limit]
    results: list[Result] = [Result(case.test, case.mode, "base", 0, "the unmutated Viper", "same", base_run.cpu, base_run.wall)]

    def one(args: tuple[int, lm.Mutant]) -> Result:
        i, mut = args
        text, map2 = apply_mutant(case.lines, case.map_text, mut)
        path = work / f"m{i}.vpr"
        path.write_text(text)
        run = run_silicon(path, env, jvm_opts=jvm_opts)
        path.unlink()
        rows = parse_map(map2) if isinstance(mut, MoveMutant) else case.rows
        kind, detail = (judge_measure if mut.cls == "measure-dropped" else judge)(base_mapped, run, rows)
        return Result(case.test, case.mode, mut.cls, mut.line, mut.desc, kind, run.cpu, run.wall, detail, case.lines[mut.line - 1].strip())

    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        results += list(pool.map(one, list(enumerate(muts))))
    base_path.unlink(missing_ok=True)
    return results, None


GENERATED_INDEX_RE = re.compile(r"^[A-Za-z]{0,2}\d+$")
TOKEN_RE = re.compile(r"\b[A-Za-z_][A-Za-z0-9_']*\b")


def generated_name(token: str) -> bool:
    """Whether an identifier carries a generated index: `__<digits>` anywhere (`v_a__0`, `kv_v_s__2_m0__0`), or an `_`-separated segment of at most two
    letters and then digits (`q0`, `amt_0`, `res_m0_m0_e0`, `hv_e0_post`, `v_ptr_struct_0_S`).  Names of the program (`v_x`, `p_n`) have neither."""
    if re.search(r"__\d", token):
        return True
    return any(GENERATED_INDEX_RE.match(seg) for seg in token.split("_") if seg)


def shape(desc_line: str) -> str:
    """The row text with numbers and generated names folded (a survivor's shape: `t__12`, `res_m0_m0_e0`, `q1` and `7` are not part of it)."""
    s = TOKEN_RE.sub(lambda m: "N" if generated_name(m.group(0)) else m.group(0), desc_line)
    s = re.sub(r"\b\d+\b", "0", s)
    return re.sub(r"\s+", " ", s).strip()


def effective_class(r: Result, row: str) -> str:
    """`r.cls`; but a `bound-widened` of an older result file (which said "a weaker row" wherever the `<` or `<=` stood) is read again from the row
    and may be a `bound-strengthened` or a `bound-moved` (without the row, the old name stands).  `guard-widened` is what a later older tool wrote for
    the same mutation in a guard of `==>`: it is read again in the same way and is never a weakened row (without the row: `bound-strengthened`)."""
    if r.cls not in OLD_BOUND_NAMES:
        return r.cls

    def change(desc: str) -> str:
        return desc.rpartition(" (")[0]  # what the mutant did, without the sentence on its strength

    m = CHECK_LINE_RE.match(row)
    mine = change(r.desc.partition(": ")[2])  # without the leading `line N: `
    for cls, desc, _new in body_variants(m.group(3), "", m.group(2)) if m else ():
        if cls in ("bound-strengthened", "bound-moved") and change(desc) == mine:
            return cls
    return OLD_BOUND_NAMES[r.cls]


def summarize(results: list[Result]) -> str:
    rows = [dataclasses.replace(r, cls=effective_class(r, r.row)) for r in results if r.cls != "base"]
    lines = ["| class | mutants | survivors | killed | invalid | CPU s (mean) |", "|---|---|---|---|---|---|"]
    for cls in CLASSES:
        cs = [r for r in rows if r.cls == cls]
        if not cs:
            continue
        lines.append(f"| {cls} | {len(cs)} | {sum(r.verdict == 'survivor' for r in cs)} | {sum(r.verdict == 'killed' for r in cs)} | "
                     f"{sum(r.verdict == 'invalid' for r in cs)} | {sum(r.cpu for r in cs) / len(cs):.2f} |")
    # a walk mutant is judged test by test (a give-back that one test notices may survive in another), so every survivor is named
    lines += [f"walk survivor: {r.test} ({r.mode}) {r.cls}, {r.desc}" for r in rows if r.cls in WALK_CLASSES and r.verdict == "survivor"]
    lines += [f"freeze survivor: {r.test} ({r.mode}) {r.cls}, {r.desc}" for r in rows if r.cls in FREEZE_CLASSES and r.verdict == "survivor"]
    return "\n".join(lines)


SHAPE_WIDTH = 0  # the whole folded row (record 0067 item 10, the coordinator's reading of 2026-12-04: fail closed); S55's tables used 160
ROW_KEYWORD_RE = re.compile(r"^\s*(assert|requires|ensures|invariant|exhale|decreases)\b")


def row_key(cls: str, row: str, width: int = SHAPE_WIDTH, desc: str = "") -> tuple[str, ...]:
    """The group of a mutant: its class, the keyword of its row and the row's folded shape (cut to `width` characters; 0: whole); for a bound class
    also the changed comparison, folded, which `desc` names between backticks (the two operands of one `<=` are one comparison)."""
    text = shape(row)
    kw = text.split(" ", 1)[0] if text else "?"
    key = (cls, kw, text[:width] if width else text)
    if cls in BOUND_CLASSES:
        m = COMPARED_RE.search(desc)
        key += (shape(m.group(1) if m else desc) or "?",)
    return key


def known_shapes(regen_dir: Path, width: int = SHAPE_WIDTH) -> set[str]:
    """The folded shapes of every `assert`, `requires`, `ensures`, `invariant` and `exhale` line of every `.vpr` file below `regen_dir`."""
    out: set[str] = set()
    for path in sorted(regen_dir.rglob("*.vpr")):
        with path.open(errors="surrogateescape") as f:
            for line in f:
                if ROW_KEYWORD_RE.match(line):
                    text = shape(line)
                    out.add(text[:width] if width else text)
    return out


def row_of(r: Result, vpr_dir: Path | None) -> str:
    """The row a result's mutant changed: the Result's own, else the line of the kept Viper (results written before `row` existed)."""
    if r.row or vpr_dir is None:
        return r.row
    try:
        return (vpr_dir / f"{r.test}.{r.mode}.vpr").read_text().split("\n")[r.line - 1].strip()
    except (OSError, IndexError):
        return ""


@dataclasses.dataclass
class Group:
    key: tuple[str, ...]
    survived: int = 0
    killed: int = 0
    stronger_killed: int = 0  # kills of a STRENGTHENING mutant: they cover nothing
    tests: set[str] = dataclasses.field(default_factory=set)
    example: Result | None = None
    example_row: str = ""

    @property
    def unkilled(self) -> bool:
        return self.killed == 0 and self.survived > 0


def groups_of(results: list[Result], vpr_dir: Path | None = None, width: int = SHAPE_WIDTH) -> dict[tuple[str, ...], Group]:
    """The (class, row shape) groups of the valid mutants (invalid ones, `unmeasured_groups`, and the base runs count nowhere here)."""
    out: dict[tuple[str, ...], Group] = {}
    for r in results:
        if r.cls == "base" or r.kind == "invalid":
            continue
        row = row_of(r, vpr_dir)
        cls = effective_class(r, row)
        key = row_key(cls, row, width, r.desc)
        g = out.setdefault(key, Group(key))
        if r.verdict == "survivor":
            g.survived += 1
            if g.example is None:
                g.example, g.example_row = r, row
        elif cls in STRENGTHENING:
            g.stronger_killed += 1
        else:
            g.killed += 1
        g.tests.add(r.test)
    return out


def owed_groups(results: list[Result], vpr_dir: Path | None, old: set[str] | None, width: int = SHAPE_WIDTH) -> tuple[list[Group], list[Group]]:
    """(new unkilled groups, old unkilled groups).  Without `old` (no `--new-vs`) every unkilled group is new."""
    new: list[Group] = []
    older: list[Group] = []
    for key, g in sorted(groups_of(results, vpr_dir, width).items(), key=lambda kv: (-kv[1].survived, kv[0])):
        if not g.unkilled:
            continue
        (older if old is not None and key[2] in old else new).append(g)
    return new, older


def c_line_of(r: Result, vpr_dir: Path | None) -> str:
    """`file:line` of the C line the example's Viper row maps to (empty: no map)."""
    if vpr_dir is None:
        return ""
    try:
        rows = parse_map((vpr_dir / f"{r.test}.{r.mode}.vpr.map").read_text())
    except (OSError, ValueError):
        return ""
    for m in rows:
        if m.vpr_line == r.line and m.category != "internal":
            return f"{m.file or r.test}:{m.line}"
    return ""


def explanations(results: list[Result], vpr_dir: Path | None, width: int = SHAPE_WIDTH) -> dict[tuple[str, str], Result]:
    """(keyword, row shape) -> a kill of a mutant that drops or weakens such a row: what explains a group of a strengthening class."""
    out: dict[tuple[str, str], Result] = {}
    for r in results:
        if r.cls == "base" or r.verdict != "killed":
            continue
        row = row_of(r, vpr_dir)
        cls = effective_class(r, row)
        if cls in DROPS_OR_WEAKENS and row:
            out.setdefault(row_key(cls, row, width)[1:3], dataclasses.replace(r, cls=cls))
    return out


def unmeasured_groups(results: list[Result], vpr_dir: Path | None, width: int = SHAPE_WIDTH) -> dict[tuple[str, ...], list[Result]]:
    """The groups of which no mutant has a verdict, each with its `invalid` mutants.  A mutant whose row cannot be read is a group of its own, keyed
    by its test and line."""
    measured = set(groups_of(results, vpr_dir, width))
    out: dict[tuple[str, ...], list[Result]] = {}
    for r in results:
        if r.cls == "base" or r.kind != "invalid":
            continue
        row = row_of(r, vpr_dir)
        cls = effective_class(r, row)
        key = row_key(cls, row, width, r.desc) if row else (cls, "?", f"{r.test} V{r.line}")
        if key not in measured:
            out.setdefault(key, []).append(dataclasses.replace(r, cls=cls, row=row))
    return out


def load_not_measured(path: Path) -> list[tuple[str, str, int, str]]:
    """A runner's list of mutants without a verdict: (test, class, Viper line, why).  A line that is not that is refused."""
    out: list[tuple[str, str, int, str]] = []
    for n, line in enumerate(path.read_text().splitlines(), 1):
        if not line.strip():
            continue
        f = line.split("\t", 3)
        if len(f) < 3 or not f[0] or f[1] not in CLASSES or not f[2].isdigit():
            raise ValueError(f"{path}:{n}: not `test<TAB>class<TAB>line<TAB>why`: {line[:200]}")
        out.append((f[0], f[1], int(f[2]), f[3] if len(f) > 3 else ""))
    return out


def with_not_measured(results: list[Result], listed: list[tuple[str, str, int, str]], vpr_dir: Path) -> list[Result]:
    """`results`, and an `invalid` result for each listed mutant that they do not already hold as one (test, class and line), its row read from the
    kept Viper (empty where that cannot be done: more than one mode, no file)."""
    have = {(r.test, r.cls, r.line) for r in results if r.kind == "invalid"}
    modes: dict[str, set[str]] = {}
    for r in results:
        modes.setdefault(r.test, set()).add(r.mode)
    out = list(results)
    for test, cls, line, why in listed:
        if (test, cls, line) in have:
            continue
        have.add((test, cls, line))
        mine = modes.get(test) or {p.name[:-len(".vpr")].rpartition(".")[2] for p in vpr_dir.glob(f"{test}.*.vpr")}
        mode = next(iter(mine)) if len(mine) == 1 else ""
        out.append(Result(test, mode, cls, line, "", "invalid", 0.0, 0.0, why, row_of(Result(test, mode, cls, line, "", "invalid", 0.0, 0.0), vpr_dir)))
    return out


def owed_report(title: str, results: list[Result], vpr_dir: Path | None, old: set[str] | None, new_vs: Path | None, width: int = SHAPE_WIDTH) -> str:
    """The `--owed` file: the unkilled groups of the covering classes; the groups that were not measured; and, in a section of their own, the groups of
    the strengthening classes with a survivor, each explained by a kill of a dropped or weakened row of its keyword and shape, or unexplained."""
    new, older = owed_groups(results, vpr_dir, old, width)
    groups = groups_of(results, vpr_dir, width)
    explained = explanations(results, vpr_dir, width)
    valid = sum(r.cls != "base" and r.kind != "invalid" for r in results)
    covering_new = [g for g in new if g.key[0] not in STRENGTHENING]
    covering_old = [g for g in older if g.key[0] not in STRENGTHENING]
    strong = [g for g in new + older if g.key[0] in STRENGTHENING]
    strong_explained = [g for g in strong if g.key[1:3] in explained]
    open_new = [g for g in new if g.key[0] in STRENGTHENING and g.key[1:3] not in explained]
    open_old = [g for g in older if g.key[0] in STRENGTHENING and g.key[1:3] not in explained]
    unmeasured = sorted(unmeasured_groups(results, vpr_dir, width).items())
    lost = [(k, rs) for k, rs in unmeasured if k[0] not in STRENGTHENING or k[1:3] not in explained]
    lost_explained = [(k, rs) for k, rs in unmeasured if k[0] in STRENGTHENING and k[1:3] in explained]
    strengthening = ", ".join(sorted(STRENGTHENING))

    def cell(text: str, limit: int = 200) -> str:
        return text[:limit].replace("|", "/")

    def compared(key: tuple[str, ...]) -> str:
        return f"`{cell(key[3])}`" if len(key) > 3 else ""

    def where(r: Result) -> str:
        at = c_line_of(r, vpr_dir)
        return f"{r.test} V{r.line}" + (f" ({at})" if at else "")

    def survivor_table(listed: list[Group]) -> list[str]:
        head = ["| class | row | survived | tests | example (test, Viper line, C line) | example row | comparison |", "|---|---|---|---|---|---|---|"]
        return head + [f"| {g.key[0]} | {g.key[1]} | {g.survived} | {len(g.tests)} | {where(g.example)} | `{cell(g.example_row)}` | {compared(g.key)} |"
                       for g in listed]

    out = [f"# {title}", "",
           f"{valid} valid mutants of {len({r.test for r in results if r.cls != 'base'})} tests in {len(groups)} (class, row shape) groups "
           f"(shape: {f'cut to {width} characters' if width else 'the whole folded row'}; a bound class's group also holds the changed comparison); "
           f"{len(covering_new) + len(covering_old)} groups of the covering classes are unkilled (no test of the set kills "
           f"any mutant of the group): **{len(covering_new)} are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason)"
           + (f" and {len(covering_old)} are old (their shape occurs in `{new_vs}`: M4.8's list)." if old is not None else " (no `--new-vs`: all unkilled groups count as new)."),
           f"Strengthening classes ({strengthening}), whose kills cover nothing: {len(strong)} of their groups have a survivor, "
           f"{len(strong_explained)} explained and **{len(open_new) + len(open_old)} unexplained**"
           + (f" ({len(open_old)} of them of an old shape)." if open_old else "."),
           f"Not measured: {sum(r.cls != 'base' and r.kind == 'invalid' for r in results)} mutants have no verdict; **{len(lost)} groups have none with one "
           f"and are unexplained**.",
           "", "A survivor is a mutant after which Silicon reports exactly the base's errors.", "", "## Unkilled groups of the covering classes", ""]
    out += survivor_table(covering_new) if covering_new else ["No new unkilled group is owed."]
    if lost:
        out += ["", "## Not measured (unexplained)", "", "| class | row | mutants | example (test, Viper line, C line) | why | example row | comparison |",
                "|---|---|---|---|---|---|---|"]
        out += [f"| {k[0]} | {k[1]} | {len(rs)} | {where(rs[0])} | {cell(' '.join(rs[0].detail.split()))} | `{cell(rs[0].row)}` | {compared(k)} |"
                for k, rs in lost]
    if strong or lost_explained:
        out += ["", f"## Rows made stronger ({strengthening})", "",
                "A group here is explained only by a kill of a mutant that drops or weakens a row of its keyword and shape."]
        out += ["", "### Unexplained", ""] + (survivor_table(open_new) if open_new else ["None."])
        if strong_explained or lost_explained:
            out += ["", "### Explained", "", "| class | row | survived | explained by (class, test, Viper line) | example row | comparison |",
                    "|---|---|---|---|---|---|"]
            rows = [(g.key, str(g.survived), g.example_row) for g in strong_explained]
            rows += [(k, "not measured", rs[0].row) for k, rs in lost_explained]
            out += [f"| {k[0]} | {k[1]} | {n} | {explained[k[1:3]].cls}, {explained[k[1:3]].test} V{explained[k[1:3]].line} | `{cell(row, 120)}` | {compared(k)} |"
                    for k, n, row in rows]
    if covering_old or open_old:
        out += ["", "## Old shapes (not owed; M4.8's list)", "", "| class | row | survived | example |", "|---|---|---|---|"]
        for g in covering_old + open_old:
            out.append(f"| {g.key[0]} | {g.key[1]} | {g.survived} | `{cell(g.example_row, 120)}` |")
    return "\n".join(out) + "\n"


def load_results(path: Path) -> list[Result]:
    known = {f.name for f in dataclasses.fields(Result)}
    return [Result(**{k: v for k, v in json.loads(line).items() if k in known}) for line in path.read_text().splitlines() if line.strip()]


def collect(paths: list[str]) -> list[Path]:
    out: list[Path] = []
    for p in paths:
        path = Path(p)
        if path.is_dir():
            out += sorted(x for x in path.rglob("*") if x.suffix in (".c", ".cpp") and x.is_file())
        else:
            out.append(path)
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--vpr-dir", required=True, type=Path)
    ap.add_argument("--classes", default=",".join(CLASSES))
    ap.add_argument("--rows", choices=("expected", "all"), default="expected")
    ap.add_argument("--max-per-class", type=int, default=0, help="at most N mutants per class per test (0: all)")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--jobs", type=int, default=int(os.environ.get("CERASTES_JOBS", "1")))
    ap.add_argument("--out", type=Path, help="one JSON line per mutant")
    ap.add_argument("--count-only", action="store_true", help="generate and count the mutants, run no Silicon")
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--plain-jvm", action="store_true", help="the harness's JVM options (none) instead of JVM_OPTS")
    ap.add_argument("--limit", type=int, default=0, help="at most N mutants per test (the first N after sampling)")
    ap.add_argument("--new-vs", type=Path, help="the regeneration from before the part: a (class, row shape) group whose shape occurs there is old, not owed")
    ap.add_argument("--shape-width", type=int, default=SHAPE_WIDTH, help="characters of the folded row shape that make a group (default 0: the whole row)")
    ap.add_argument("--owed", type=Path, help="write the new, unkilled groups to this markdown file")
    ap.add_argument("--from-results", type=Path, action="append", default=[], help="read the results of an earlier run (--out) instead of running Silicon")
    ap.add_argument("--not-measured", type=Path, action="append", default=[], help="with --owed: a list of mutants without a verdict (test, class, line, why; tab-separated)")
    ap.add_argument("tests", nargs="*")
    args = ap.parse_args(argv)
    if bool(args.from_results) == bool(args.tests):
        print("give test files or directories, or --from-results, not both and not neither", file=sys.stderr)
        return 2
    if args.new_vs is not None and not args.new_vs.is_dir():
        print(f"--new-vs: {args.new_vs} is not a directory", file=sys.stderr)
        return 2
    if args.not_measured and (args.owed is None or args.count_only):
        print("--not-measured needs --owed, and not --count-only: nothing else reads the list", file=sys.stderr)
        return 2
    try:
        args.listed = [m for f in args.not_measured for m in load_not_measured(f)]
    except (OSError, ValueError) as e:
        print(f"--not-measured: {e}", file=sys.stderr)
        return 2
    classes = frozenset(c for c in args.classes.split(",") if c)
    if not classes <= set(CLASSES):
        print(f"unknown class: {sorted(classes - set(CLASSES))}", file=sys.stderr)
        return 2
    if args.from_results:
        loaded = [r for f in args.from_results for r in load_results(f)]
        return finish(args, loaded)
    env = None if args.count_only else silicon_env()
    work_root = Path(os.environ.get("TMPDIR", tempfile.gettempdir())) / f"viper_mutate.{os.getpid()}"  # removed at the end
    all_results: list[Result] = []
    sink = args.out.open("w") if args.out else None
    for test in collect(args.tests):
        case = load_case(test, args.vpr_dir, classes)
        if isinstance(case, str):
            print(f"skipped {test}: {case}", file=sys.stderr)
            continue
        if args.count_only:
            targets, measures = row_targets(case, classes, args.rows)
            say_unwalked(case, classes)
            muts = sample(generate(case.lines, targets, classes, measures=measures, positive=not case.expected), args.max_per_class,
                          random.Random(f"{args.seed}:{case.test}"))
            for m in muts:
                all_results.append(Result(case.test, case.mode, m.cls, m.line, m.desc, "uncounted", 0.0, 0.0))
            continue
        results, bad = mutate_case(case, env, work_root / re.sub(r"\W", "_", case.test), classes, args.rows, args.max_per_class, args.seed, args.jobs, args.limit, [] if args.plain_jvm else None)
        if bad is not None:
            print(f"base differs {case.test}: {bad.detail}", file=sys.stderr)
            results = [bad]
        all_results += results
        if sink:
            for r in results:
                sink.write(json.dumps(dataclasses.asdict(r)) + "\n")
            sink.flush()
    if sink:
        sink.close()
    shutil.rmtree(work_root, ignore_errors=True)
    return finish(args, all_results)


def finish(args: argparse.Namespace, results: list[Result]) -> int:
    if args.summary or args.count_only or args.from_results:
        print(summarize(results) if not args.count_only else f"{len(results)} mutants")
    if args.owed and not args.count_only:
        old = known_shapes(args.new_vs, args.shape_width) if args.new_vs else None
        results = with_not_measured(results, args.listed, args.vpr_dir)
        args.owed.write_text(owed_report(args.owed.stem, results, args.vpr_dir, old, args.new_vs, args.shape_width))
    return 0


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main())
