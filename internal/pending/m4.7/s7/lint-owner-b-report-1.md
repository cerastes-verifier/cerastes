# lint-owner-b report 1 (M4.7 s7): the lint of Part B2 (record 0076 item 23)

**Outcome: done. `build/m4.7/s7/part-b2-lint.patch`** (sha256 `535a4a875f66889509a7004b846414e880e58f55df24004d9b793a43338527cd`), `scripts/` only. It applies with `git apply` to `5b4471598e`'s `scripts/` and gives the bytes of the worktree's files. HEAD has since moved to `5e91b32caa`, which changes nothing under `scripts/`. The same changes stand uncommitted in `$W/scripts` (19 entries in `git status`). [R]
No decision is needed. No verifier run used Silicon (regeneration hook only; self-test binary through `memrun`).

## What the lint requires for a place `*n` [R]
Taken from the earlier b-dev work: the cell as the copy of a parameter whose `requires` holds the same predicate over `p.f`; the written `owns(*p)` once in the invariant; the unit over the bare read; the two-armed guarded read; `old(..)` over the formal's cell; one cell per loop plus at most one instance of the same predicate over a holder.

**New, and a hole in the b-dev lint:** none of the ten rows of the written atom was required, at either place: each could be dropped and the file stayed clean (probe, `probe.py`). Now (`loop_cell`, `lint_loop_cell_rows`):
- the ten rows, exact and in order, right before the separation rows, before the loop and at the back edge (so after the framing row and before the first leak row), each `assert.failed` / `permission`;
- `aw_v`, `aw_d` assigned once before the loop, `write`; `aw_l` once, the cell's liveness amount;
- the atom's invariant line states the pointer's well-formedness (`leaves[3]`) after the flag.

**The mutants also had a hole:** for a formal's pointee, `_ref_loops` ended its block at the framing row, so no `ref-row-*` mutant touched the separation, held or liveness rows. Fixed; five classes added (`ref-atom-dropped|weak|other|moved|amount`); `ref-getter-other` also gives the old value over the copy and the guarded read under another amount.

## Proof [R]
| check | result | log in `s7/lint-owner-b/` |
|---|---|---|
| `test_lint_viper.py`, 6 shards | 2,933 tests, 0 failures, 0 errors (15 new, `RefPlaceLoopTests`) | `suite_test_lint_viper_*.log` |
| `test_lint_mutate.py`, 2 shards | 143 tests, 0 failures, 0 errors (2 new) | `suite_test_lint_mutate_*.log` |
| `base/vpr` | 15,534 files clean | `base_vpr.log` |
| `base/st` | 5,200 files; the only problem is "no MANIFEST", as in B1 | `base_st.log` |
| B2: drafts (both modes), page example, 40 `ref_*` self-test cases, emitted with `frozen/b2` | clean | `lint_new.log` |
| B1: drafts emitted with `frozen/b2`, the `b1c` set, `q76_refloops` and `ghost_guard` fixtures | 5,433 files clean | `lint_b1set.log` |
| every `ref-*` mutant over the B2 emissions | 3,822, 0 accepted | `mutref.log` |

`emit_b2.sh`, `lintset.sh <scripts> <log>` and `mutref.py <scripts> <vpr>...` in the same directory repeat the B2 checks if the audit changes the emitted text.

## What the lint does not require (as in B1 and in ordinary loops) [R: probe]
- Record 0038's lines: the framing rows of the user's clauses, and the automatic place's back-edge rows `perm < kv`, `< kl`.
- Several invariant lines of the automatic place and of the written atom can be removed one at a time without a finding, among them `(p != null && x == p) ==> (kv == write && kd == write)`, the `aw > none` guard line and the value-kept lines. The entry and back-edge rows above check the same amounts. A presence rule over loop invariant lines would be M8 [I].

## Limits
- The atom's shape (member lengths) is read from the loop's own invariant line, not checked against the struct's type: a row and that line weakened alike would pass [I, from the code].
- The fixtures are `frozen/b2` emissions; the four `ref_place_*` and three `pred_place_loop_*` files are byte-identical in Viper to a fresh emission.
