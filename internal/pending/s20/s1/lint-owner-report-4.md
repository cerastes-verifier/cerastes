# lint-owner report 4 (lint-owner-2): audit VL, its re-read (auditor-report-6), and a correction to report 3

## Final state (supersedes the `-c` patches below)
**`l2d` stands: `refs/tmp/s20-s1-l2d` = 4d1a7b66c5, `lint-owner/2l-d.patch`, on HEAD e741337cb8. The working tree's `scripts/` are exactly l2d** (rule D's part is out of the tree, `testdata/below/` removed).
- `lint-owner/3l-d.patch` = rule D alone on top of l2d (`refs/tmp/s20-s1-l3d` = 8fd182f165), copied to `internal/pending/s20/part3/3l.patch` (byte-identical) [R].
- The re-read's should-fix, taken: `_owned_acc_row` begins with `qt = slot_form(qt)` (one line, in 2L and 3L). `range_offset_error`'s two changed texts give l2b's findings (2 on the `requires` row, 3 on the `assert` row), where l2c raised `AttributeError` [R]. Unit test `test_a_read_trigger_row_outside_an_invariant_is_refused_without_a_traceback`, fixture `read_trigger/range_offset` (c2's emission, equal to the base's).
- l2c to l2d: that line, the test, the fixture, one README line. Nothing else [R: `git diff --stat`].
- Crash search, because my differential had moved `invariant` rows only: a read trigger (alone, and with the values frame) put on 590 rows of the offset-range corpus files of all five statement kinds, with the fixed lint: no traceback; the same tool on one of the auditor's files with l2c finds the crash (3 rows) [R: `lint-owner/vl/crash_fuzz.py`, `fuzz-off.log`].
- Tests on the tree (= l2d) after it: `ReadTriggerValuesRowTests` `ArrayQuantifierTests` `PartDHeapViewTests` (36), `RdtrigClassTests` (3): OK. `2l-d.patch` and `3l-d.patch` apply in order to a clean copy of HEAD and reproduce the lint files and testdata [R]. Not rerun after the one-line fix: the corpus and self-test lint, the other mutation classes (the change acts only where a raw read-trigger row reached `_owned_acc_row`, which no emitted text does [I, the re-read's finding]).
- Also from the re-read, not changed: `keys_of` of the frozen arrays parses such rows raw and gathers `acc` rows only (harmless, as the two `loop_*_places`); `slot_trigger_line`'s `invariant` condition has no test of its own (another rule refuses the same line).

---
# The work on audit VL (`2l-c`, `3l-c`)

**Outcome: both items fixed in 2L and 3L; uncommitted. No stop, no decision needed.** S = `build/s20/s1`. [R] = read or run by me, [I] = inferred.

## Patches and snapshots
- `lint-owner/2l-c.patch` (rules A to C alone, 25 files), `refs/tmp/s20-s1-l2c` = 24caba6465.
- `lint-owner/3l-c.patch` on top (17 files), `refs/tmp/s20-s1-l3c` = 0cf43cad9b. The working tree's lint files equal l3c.
- `HEAD` moved to e741337cb8 (Commit 2) during the work; it touches nothing under `scripts/`. Both snapshots are recut on it; the patch files are byte-identical and apply [R].

## Item 1: rules that skipped a read-trigger row
Helper `slot_form(body)` (new, beside `read_trigger_row`), called once in each rule. **Four rules, not three**: `index_groups` also got None (it could only have made the lint stricter: it gathers the groups in which a one-binder length fact with a count other than 1 is accepted).
Lines changed, at l2c (at l3c) [R: `git diff -U0`]:
| function | l2c | l3c |
|---|---|---|
| `index_groups` | 14707 | 14707 |
| `_first_range_of_row` (one line added, for `lint_offset_loops`) | 16715 | 16715 |
| `lint_copy_source_rows` | 17163 | 17163 |
| `slot_form`, `slot_trigger_line` (new, 22 lines) | 17525 | 17541 |
| `lint_body_index_rows` | 25914 | 26013 |
| `lint_fn_cells` (3 lines added) | 38435 | 38534 |
Rule D's rows go through the same helper: without the ghost conjunct they parse as leaf rows (`BelowGhostTests`, new case) [R].

What I looked at [R]:
- every caller of `parse_range_quantifier_full`, `parse_leaf_row`, `parse_index_row`, `parse_block_row`, `parse_block_leaf_row`, `parse_quantifier`, `parse_range_quantifier` (static list, about 110 sites);
- a run over 360 files that hold such rows, recording which callers received one: the four above, `loop_leaf_places` and `loop_member_places` (they gather `acc` rows only, so a values row drops out with either trigger: left alone), and `read_trigger_row`;
- a differential, for skips that no parser call would show (a rule that filters by its own regex): mutations of one row of each of 27 shapes, the new lint with the read against the base's lint with the slot (rule D files: the new lint with the slot). l3c: 686 mutants, 430 refused by the reference, **0 passed by the new lint**. Against l3b the same tool reported 9 to 10 skips, so it sees them.

## Item 2: the function pointer
`lint_fn_cells` reads the line with the slot as trigger only when it is an `invariant` whose row `read_trigger_row` accepts (trigger = the read of the row's own slot and field, the row keeps that read). Refused still [R, unit test]: another element's trigger, a fact beside the frame, an order, the slot's set beside it, the same text on an `assert`. Fixture `read_trigger/fn_member`.

## Item 3: mutant classes (7 -> 16) and fixtures
New fixtures, `frozen/c2`, C23: `pointer_range`, `offset_range`, `fn_member`, `copy_source`.
| class | on l2b's lint [R] |
|---|---|
| `rdtrig-offset`, `-offset-count`, `-member`, `-copy-root` | every mutant passes (skipped rules) |
| `rdtrig-count` | the pointer range's 2 pass; the 4 on local arrays are refused already |
| `rdtrig-other-value`, `-on-acc`, `-on-flags`, `-on-range` | **all refused: l2b was right here**; they fail only on a weakened lint (below) |
All mutants of the 16 classes on the 7 fixtures are refused by l2c/l3c. As unit tests, on l2b's lint: 9 cases of `ReadTriggerValuesRowTests` fail (function pointer text, index groups, the 7 skipped-rule cases) and `RdtrigClassTests` fails [R].
On c2's real files with read rows (218, under l2d, one mutant per class and file, 120 s time box): 116 files reached, 1286 mutants, all refused at their line [R: `lint-owner/vl/sweep.log`]. `-copy-root` and `-member` had no occurrence there, `-count` 2, `-offset` and `-offset-count` 4 each. The full run over all 218 files (up to 8 per class and file) was stopped unfinished: **not measured**. The audit's note 5 says a count one too large on a local array is accepted by the base's lint too, so `-count` may leave survivors on a larger corpus [I].

## Item 4: report 3's sentence was wrong
Report 3 said five weakened lints each fail both test files. They ran in copies holding `scripts/` alone, where the real-text tests fail for lack of the decision records, weakened or not. Redone in complete copies with an unweakened control (passes) [R: `lint-owner/vl/weak.py`, `weak{1,2,3}.log`; V = `ReadTriggerValuesRowTests` + `BelowGhostTests`, M = `RdtrigClassTests`]:
| weakening | V | M |
|---|---|---|
| refusal of two or more sets off | pass | pass |
| `.d_` accepted as the read | pass | pass |
| `read_trigger_row`'s refusal ignored | pass | pass |
| of two sets the second is taken | fails | fails |
| invariant-of-a-place condition off | fails | pass |
| bounds check off | fails | pass |
| consequent check off; trigger's field untied from the kept one; every row kind takes the read | fail | fail |
| `slot_form` gives the raw row; `_first_range_of_row`, body index rows, or copy source rows without it | fail | fail |
| `index_groups` without it; function pointer reader takes the line as written; or any line with a read trigger | fails | pass |
The three that stay green are doubled by the older rules, which refuse the same row: the auditor's note 6 is right.

## Checks [R]
| check | result |
|---|---|
| l2c and l3c over c2's changed or new corpus files (276) and changed self-test files (126), token check on | clean |
| 200 unchanged files (100 corpus, 100 self-test): the base's lint, l2c, l3c | same findings (none) |
| l3c over `d3b`'s 36 changed self-test files and 450 emissions of the row's tests | clean |
| `2l-c.patch` on a clean copy: `ReadTriggerValuesRowTests` `ArrayQuantifierTests` `PartDHeapViewTests` (35), `RdtrigClassTests` `LoopClassTests` `GenerationTests` `LendClassTests` `FnptrClassTests` | OK |
| final tree: the lint classes with `BelowGhostTests` (43), `RdtrigClassTests` `BelowClassTests` `LoopClassTests` (10) | OK |
| whole lint suites, `run_selftests.py`, `check.sh` | not run (yours) |

## Found, not mine, not changed
**The lint refuses a right text of the base** [R]: a range at an offset over structures with a member array (`requires cerastes_owns_range(p + 1, n - 1)`, `struct M { int a[3]; int m; int n; }`, a loop that writes `p[i].n`). The base's own emission gets the same 22 findings under the base's lint ("`forall` outside the shapes of decision 0059"), on `requires`/`assert` rows as well as the loop. No corpus file has the form. Text and `.vpr`: `lint-owner/vl/emit/offset_member.gap.vpr`, `offset_range.base.vpr`. `verify` does not run the lint; a test of that form would turn the corpus lint red.

Counsel calls: none.
