# test-mutator-A3, report 1: the field's recordings read against the source (items 1 to 3)

## Outcome
**No stop.** [run] No `cno_literal`, `cno_empty_initializer` or `cno_enumerator` in `S/edg-backend-A2/rto.diff` (commit 789b19d6a7)
stands on a constant whose text does not fit it. Nothing to decide. Nothing in F was changed.

## Item 1: every added `origin:` line
- [run] The stock `cpfe` of lane build `m86` (old computer) was run over all 20 variants of the ten tests; its filtered output equals the
  20 recordings line for line.  The older tests: every record with an `origin:` line is identical between an `m86` run and the recording
  (cp recordings: the run goes through cpfe-cp, then the display of the generated C++; one record differs only in a mangled name).
- [run] So each constant was joined with source text in the full display: ten tests through the referring variable, node or type
  (`join.py`, `origins.py`), and by the constant's own start and end where it has them (`span.py`); older tests by start and end
  (two constants have none: the node gives `nullptr`, and `"abc"`).
- [read] Every joined line was read.  Literals: one token, or a braced list on an aggregate, joined strings, `#x`, `__FILE__`, a
  macro name that expands to one literal, or an enumerator definition with a one-literal initializer.  Zeros: `{}`, `T{}`, a member
  left out before one with an initializer, the `return` added to `main`.  Enumerators: the name as written, parentheses or qualification.
  The long list's 6612: the macro `K`'s 7s, 'a', 'b', '\xfd' to int, '\xff' and 4294967295u to long long; every changed value has none.
- [run] No constant of any of these displays has both an expression/scope reference and the field; no definition holds value 3.
- [run] 244 origin-bearing records in the `.matches.txt` files equal the record of the same number in their `.txt`; the 245th line
  is the cp match of `Untouched`, which starts mid-record.

## Item 2: every other changed line
- `changes.log` (cp): 20 lines "REQUIREMENTS NOT MET", the ten tests times two variants.  No other non-`origin:` line in an older test.
- `gnats-26294-fn-disp` (both configurations): [run] variant 5, pin against m86: the `J` of `gn<1>`/`gn<2>`, a default `= I`, has no
  field, the explicit literal has one, so they are two constants now (M6).  The hunk holds new entries and renumbering only.
- `gnats-27216` (cp, two variants): [run] the whole generated C++ of pin and m86 differs in `(0)` -> `((int)0)` at line 181 only
  (the source writes `Constructible<Ts, Us>{}`).  [inferred] cause: `int{}`'s constant no longer shares the plain 0.

## Item 3: do the regexes bite
- [run] All `match_regex` of the ten tests pass on both recordings.  Every negative one has an origin guard, and its selector without
  the guard finds a record, except the "no record has both origin and expr" line in enum-truncated, list-operand, long-list and
  zero-operand, whose recordings hold no `expr:` at all (it still fails if one gets both; not a fault).
- [run] Seven changed expectations, each passing before and failing after on both cases (`S/test-mutator-A3/mut.py`): birth 1001 -> 1047
  (B1047, no origin); operand `+2002`'s negative -> 2001; enum `+V11`'s negative 3011 -> 1500; enum E01's use -> E12; zero Z03
  empty -> literal; long-list 254U -> 97U; string negative -> "two_literals".

## Item 4: not done
F's head is now `b44db95e4d` (the event, committed 04:56Z), but it has no recordings yet (no `.GH-pp-events-operand*.rto`, the old
`.rto` unchanged) and `edg-backend-A3-state.md` (04:41Z) does not say so.  Resume when the `-W` recordings are in F.

## Not covered
The other configurations (32-bit, macos, windows, variants, legacy) have no recording in the diff.  `m86` was taken as the commit's
code on the evidence of the identical output, not by its source.  No counsel call.  Nothing of mine is running.
