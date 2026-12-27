# Scoped re-read of Part A's fixes (Opus), M4.5e1f session 1

Tree: AW = build/m4.5e1f/s1/r1-wt at 29f7bc11e1 (refs/tmp/e1f-s1-r1). 21:01 to 21:21 New York, 2026-12-26 (02:01Z to 02:21Z). Binary: W/build/cerastes (its sources are byte-identical to AW's in the files read here). All paths below are under AW.

## Verdict

**Clean: nothing blocks.** Audit A's S2, Audit L's S1, S2 and note 1 are closed. No fix accepts a text that was refused, lifts a refusal, or prints a statement that was not printed. Item 1's proof is whole. One should-fix: question 1917's exception misses a shape that breaks the same time rule (fail closed: no verdict, exit 3).

## BLOCKING

None.

## SHOULD-FIX

**R1. `least_here`'s exception does not cover an OWNED range beside two read cells** (src/vir/lower.cpp 20102 to 20149, the `return ranges == 0 || (ranges == 1 && cells < 2)`). `ranges` counts read ranges only, so with an owned range it is 0 and the cells are never looked at. Measured (whole `cerastes verify`, one run at a time through memrun, load 19 to 40):

| program | base | r1 |
|---|---|---|
| owned range, `reads(*x)`, `reads(*y)`, one keep, one lend, a false check | `check` in 111 s and 83 s | no verdict in 200 s, nor in 300 s (exit 3) |

The plan's limit is 1.5 x base + 10 s: 177 s at most. This is the shape that widened 1917 (167 s on the base, none in 300 s), with `owns_range` for `reads_range`. Table T-S lists "beside an owned range" as not concerned; that was measured without the cells.
- Fix, one of: count an `OwnsRange` site of the lent fields for the two-cells half (`(read ranges + owned ranges) >= 1 && cells >= 2`), after checking which approved flips it would undo; or word the limit in item 3 and T-S and accept it.
- Not measured: two read cells beside a LOCAL array (no range in `requires` at all), which also has `ranges == 0`.
- Source: `void f(int *p, int n, const int *x, const int *y) requires(owns_range(p, n) && n > 1 && reads(*x) && reads(*y)) { keep_slot(&p[1]); int v = peek(p, n); check(v == 12345); }`, `keep_slot` and `peek` as in orch/s1/hdr.h, `peek` ensuring `r == p[0]`.

## NOTES

1. **Record 0081 item 3's words and the code differ on array parts.** The record counts "an array part of a `reads` atom" as a read range; the code counts one per SITE, so one `reads(*s)` with two `int` array members is one range and takes the least (4 statements emitted). The code's choice is right on time (a wrong program: 9.7 s base, 10.7 s r1, one run each). Fix the words: "a `reads` atom with array parts, counted once". Otherwise the condition is what 1917 says and nothing more: probes with a second range under a guard, an element atom `reads(q[i])`, or two read globals as the cells all keep the first slot (0 statements).
2. **A guarded atom lent by a function that holds a literal is refused by the whole lint, before and after the fixes.** `(g ? <cap> : write) / 2` fails the snapshot rule (decision 0038 item 9), although `lint_least` accepts its statement; the new twin for that form reads `lint_least` alone. The base's lint refuses the base's text of the same program at the same two bindings. Fail closed; a committed test of that shape would turn the lint red.
3. **`reads(p[i])` over a structure whose ONLY member is an array is refused at 4 rows** (the row with one `len(member(..)) == N` fact at an offset), by the lint of r1, of l1 and of the base. Not opened by the fixes; D5 does not reach it. Fail closed, same consequence.
4. **S2's check is on the amount only**, as Audit L asked. A lend whose base or count argument is changed, or another method that takes the same amount, still lints clean. Harmless: the statement stays satisfiable and Silicon checks the call.
5. Files not finished when I read them: lint-corpus-fix3.log and battery-tests-fix3.log are empty (runs still going), and lint-owner-report-3.md ends at an empty "## Checks".

## The specific questions

- **`_first_range_of_row` (scripts/lint_viper.py, above `lint_offset_loops`): no wrong bound that L1 passes, and it does not raise.** The bounds come from the raw text of the same `_flatten_and` call that `parse_index_row` has already accepted, so there are always two conjuncts. Where the shape differs, `removesuffix`/`removeprefix` leave text behind (`<=(k)`, `=(..)` from `k <= ..`, `false||(..)`), which never equals a K or N of the `requires`: refused. 19 altered rows: L1 refuses 10; the 9 it passes or does not read (swapped conjuncts, `<` for `<=`, a regrouped `&&`, a count `(1)`, and so on) are all refused by another rule. Fuzz: 60,000 altered rows, 19,875 read, 0 exceptions.
- **`_least_capped_amount`: alone it does not tie D, N or the guard** (`write / 1`, `/ 999`, `false ? .. : write` match). In the whole lint a wrong D and an odd guard are refused by the snapshot rule; a wrong N (`/ 999`) lints clean, as it does under l1's lint. Never a soundness matter: it only says which local is the amount, and the lend is Silicon's to check. Sums, products, a second division, a swapped comparison, `||` in the test and `write` as the cap are all refused.
- **Statement text:** S2's fix in src/viper/emit.cpp adds refusals only; the composition of bound and witness is unchanged. Bound and witness still come from one `range`, one `recv` and one `field`, the guard's count is the range's by text, and names and witnesses are now over one canonical number that is new in the method, so two equal witnesses cannot be printed. A literal count of 0 is refused; no legal emission has one (zero-length and flexible array members are rejected by the front end, a callee's literal count is bound to a local first).
- **Legal emissions refused now: none found.** 198 current files with a statement (new tests, self-test, T-S, orch probes): 644 statements, 644 accepted by `lint_least`. L1 of r1 against l1 over 380 files with an atom at an offset, and 49 with a two-binder offset row: no difference, no exception. My literal-holder probe (guarded, two atoms, array parts): 10 of 10 statements accepted.

## Reproduced

- Audit L's S1: mutator class `loop-assert-bounds-differing` on element_array.base.vpr: 4 clean of 9 under l1, 0 of 9 under r1 (`call-row-bounds-differing`: 0 of 9 under both).
- Audit L's S2: the kept mutant range_least_loop_body.c23.call-dropped.108: under l1 the statements are accepted (its one problem is the map entry of the blank line); under r1 refused at the statement for the missing amount.
- `ElementRowAtOffsetTests` and `LeastStatementTests` on AW: 40 tests, OK.
- 1917's rule by statement counts of my own C probes: 0 for two read ranges (the second guarded, or an element atom) and for a range beside two read cells. The range-beside-a-structure case I took from the self-test's case and log.

## Not checked

- il-analyst's printer feed (62 cases): I read its output and the code, and did not re-run it. The self-test's 5,545 cases: its log only.
- The full lint, battery, test_lint_mutate.py and the token tests; lint of the corpus.
- 1917's timings in s1-time.md and orch/s1: read, not re-run. My own times are one or two runs each on a loaded machine.
- C++20 mode of my probes; loops and copies; Part D; anything outside the two diffs and record 0081 items 1, 3, 7 and T-S.

Nothing of mine is left running. Probes are in the scratchpad only; nothing was written to the repository but this file under build/.
