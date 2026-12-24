# lint-owner report 1 (M4.7 s7): the lint for record 0076 item 23

**Outcome: the B1 patch is final and verified: `$S/part-b1-lint.patch`** (sha256 `4b42649babd5960f4f9b7e28e4967fc20e3cf698df9b996205cfdbee1def1cd6`), against `4ae916ed68`, `scripts/` only, nothing of B2 in it. It applies with `git apply` to the bytes I tested. [R]
B2 is written in `$S/b-dev` and clean on every B2 emission I have, but it has **no unit tests of its own and has not been through the suites or the base corpus** since its last edits.
**I have no SendMessage tool**, so this hand-back is the "one line" you asked for, and it ends my run. I am far past 300k tokens: give B2's rest to a fresh agent.

## B1: what the patch holds
- `lint_viper.py`: `loop_cell` (positive identification of the instance over a local's cell: the allocation, handed out as a place argument, the two carry lines with each amount looked up, the units after them, at most one more instance of the same predicate over a plain variable), `lint_loop_cell_rows` (framing row before any read; the block of `instance_block_rows` with the separation row against each instance, before the loop and at the back edge, `permission`), `cell_read_view` (a getter's guarded read of record 0038 item 6 reads as the cell's value; the unit is never rewritten), cell values in rows accepted only in a loop that holds that cell, no getter over a cell as a measure.
- **The guarded `check`** (your item 2): `ghost_getter_units` accepts `assert G ==> (perm(P(a)) > none)` where `G` is the condition under which the line evaluates the unit (`unit_occurrences`: `||`, `&&`, `?:`, `==>`); only on an `assert` line. A row's condition must be exactly that of one evaluation of the instance on the line, and every evaluation must be covered by such a row (textual subset of conjuncts). `ghost_framing_row` also accepts a conclusion that no getter of the prior reads when a unit below in the run evaluates that instance under exactly the prior (`h == 1 || g == 2`).
  - **Wider than the words "under the same guard"; please have it read:** the overflow row of `len(h) + len(g)` under a guard evaluates each application a second time under one more condition, so one row covers both.
  - Still refused, as before: a guarded getter in a ghost assignment or a lemma argument.
- `lint_mutate.py`: ten `ref-*` classes and `guard-row-dropped`, `guard-row-condition`.
- Tests: `RefLoopTests` (14), `GuardedCheckTests` (5), `RefClassTests`, `GuardRowClassTests`. Fixtures: `testdata/q76_refloops/` (emitted by b1c), `testdata/ghost_guard/` (13 guard shapes from `shapes.c`, plus the false-alarm draft).
- Your item 1: the expected phrase is now "the cell of an address-taken local", which both B1's and B2's message holds.
- `shard.py` (your note): confirmed. It had no `__main__` guard; `test_lint_mutate`'s `--jobs 2` test starts workers by forkserver (Python 3.14), a child re-imported `shard.py` as its main module and ran the suite again, and the outer test ERRORed. Guard added; the script is mine, not in the tree.

## B1: verification on the final patch [R]
| check | result | log in `$S/lint-owner/` |
|---|---|---|
| `test_lint_viper.py`, 6 shards | 2,918 tests, 0 failures, 0 errors | `b1_test_lint_viper_*.log` |
| `test_lint_mutate.py`, 2 shards | 141 tests, 0 failures, 0 errors | `b1_test_lint_mutate_*.log` |
| `$S/base/vpr` | 15,534 files clean | `b1_base_vpr.log` |
| `$S/base/st` | 5,200 files, one problem: "no MANIFEST" (the directory has none); no file refused | `b1_base_st.log` |
| B1 set (frozen b1c: the drafts in both modes, `ref_*` self-test cases) and both fixture directories | 126 files clean | rerunnable: `emit_b1c.sh` |

## Limits (B1)
- A predicate loop with no unit at all (only `fold`/`unfold`) that carries a local's cell is not refused by the lint: the "only the unit's own permissions" rule applies to loops that hold a unit, as before. The encoder and `check.cpp` refuse it.
- Presence of record 0038's own lines in such a loop (back-edge `perm < kv`, `kv > none`, flag, value-kept) is not required, as in ordinary loops (the audit's note).
- The new `loop_cell` rules and their messages were not compared with `$S/part-b-rows.md` line by line beyond what the emitted files show.

## B2: state (`$S/b-dev/scripts`; diff as `$S/part-b-lint.patch`, sha256 `059461f8…`, B1 and B2 together)
- Done: `loop_cell`'s formal path (`x := p`, `p`'s `requires` holding the same predicate over `p.f`, the automatic carry over `p`, the written `owns(*p)` once), the two-armed guarded read and its framing row, `old(g(p.f))` over the formal's cell only, the `ref-*` classes over `p`'s carry and `old`. 86 files clean: the B2 drafts in both sets, the `ref_*` cases (B1 and B2), both fixture directories (the B2 drafts and binaries of about 14:55Z to 15:05Z; later lowering changes not re-emitted).
- Missing: (1) B2 unit tests in `RefLoopTests`/`RefClassTests` (requires without the instance, written atom missing or doubled, `n` assigned, `old` over the copy, the guarded read with the wrong amount); (2) a rule, if wanted, that the written atom's permission row stands before the separation row: only the framing row's place is checked; (3) rebase on the landed B1 (`strip_b2.py` in `$S/lint-owner/` turns b-dev's files into B1's, so B2's patch is b-dev's files diffed against them); re-emit the B2 fixtures from a frozen B2 build; both suites; base corpus.
- b-dev's `q76_refloops` B1 fixtures come from the B1+B2 build and differ from the patch's: keep the patch's when B1 lands and add the `ref_place_*`/`pred_place_*` ones.

## Difference from S63 and the record, found in the emitted text
A getter in a loop's invariant is over the guarded read `(kv > none) ? x.f : null` (B2: two arms), not the bare read; the unit, rows and exemptions are bare, as item 23 says. The lint accepts the guarded read only with this loop's own amounts.

## Processes
None of mine is left running (`ps`). No verifier run used Silicon: emissions went through the `silicon_timeout` hook. I edited only my files in `$S/b-dev/scripts`; nothing in `$W/scripts` or `$W/src`; no git command that writes.
