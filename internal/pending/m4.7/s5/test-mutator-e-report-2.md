# test-mutator-e report 2: Audit N's additions and Part N1's mutation lane

**Outcome.** No must-fail program verified on any run. The whole set on **n2f** (every file of `tests/` and the page pair): **374 passed, 0 failed, 0 skipped**, native-ok clang 47 and
GCC 47 [R] (`test-mutator-e/run7.log`, 4 jobs, 7 min).
Every kind of row Part N1 adds has a killed mutant with its test or a stated reason (table). No missing check found.

## Added since report 1 (all under `$S/part-n-tests/tests/`)
- Audit N (`test-mutator-e/gen2.py`): `return_separation` (e20), `callback_owns_cell` (h04), `fnptr_create` (b20,
  `leak`), `fnptr_result` (b21, `leak`), `fnptr_owns_type` (b22, `permission` twice), `fnptr_create_plain` (b24),
  `reject_other_list_place` (c39, e04), `reject_other_list_plain` (a43, l01), `sink` + `sink_leak` (l04), `int` +
  `int_stale`, `nonnull` + `nonnull_false`, `cells` + `cells_element_false` + `cells_uninit` (global, element, heap,
  member of a fresh node), `spellings` + `spellings_disposed` (`n[]`, typedef of typedef), `reject_static_local` (f06).
- `reject_other_list_*` need n2f (n1f accepts them); their four lines matched as predicted.
- Mutation lane: `clear_keeps_list`, `return_unfolded`, `claims_unchanged`, `claims_no_longer`, `push_unbounded`,
  `destroy_keeps_pointer`.
- Corrected after their first run (not pre-registered): `cells*` (the local `init_empty` lacked `nodes_count(*n) == 0`),
  `fnptr_owns_type` (two lines: separation and held row), `fnptr_result` (no call through `f`, see below).

## Mutation lane
`viper_mutate.py` over the 56 must-fail tests of report 1's set on n1f: 924 mutants, 75 killed (32 `lost`, 16 `verified`, 27
`new`), 849 survive by the set of (category, line); 87 unkilled groups, 66 old (M4.8's list, record 0067 item 10),
21 new; `test-mutator-e/{mut.jsonl,mut.log,owed.md}`. Then the six new twins: `mut2.jsonl`. Targeted mutants judged
as the harness judges (distinct messages): `test-mutator-e/msgmut.py`. Rows below are over the cell's value `V`.

| Row | Killed mutant: test | Otherwise |
|---|---|---|
| separation, at a return | dropped: one `permission` instead of two: `return_separation`, `callback_owns_cell`, `ensures_only_no_store`, `loop_nulls_cell` | the tool calls these survivors (it compares sets) |
| separation, at a call | only strengthened (`guard-true`) | dropping it changes the message only (`keep_self_cell`: the held row fails at the same call); with the held row dropped too, Silicon's own precondition check fails. It cannot fail alone: an instance held at `write` beside a lend of the cell's liveness makes the two liveness cells distinct |
| held instance, call | dropped: `destroy_twice`, `keep_no_instance` | |
| held instance, return | dropped: `return_unfolded` (a `leak` replaces the `permission`) | |
| held liveness, call and return | only strengthened (`guard-true`) | no C program has `P(V)` held and `V`'s liveness not: every contract unit moves both, `unfold` keeps the liveness, `free` needs what the folded predicate holds. 0070 item 3's row, with `V` for the identifier |
| leak exemption `x == exm` | dropped: `clear_keeps_list` verifies | also `clear_no_dispose` (one error instead of two) |
| bound `perm(P(exm)) <= write` | dropped: `clear_extra_null` verifies | |
| snapshot `exm_P0__0 :=` | assignment replaced by `null`: the positive `push.c` fails with two `leak`s (no mutation class covers an assignment) |
| `perm(P(V)) > none` before a getter | none (22 mutants) | implied by the held row `>= write` that precedes it |
| measure over `*n` | dropped: `append_one_no_shorten` and two others | |
| getter claim at a return (`==`, `<=`) | dropped: `claims_unchanged`, `claims_no_longer` | |
| getter in a callee's `requires` | dropped, widened: `push_unbounded`, `pop_caller_empty` | |
| `*n == NULL` at a return | dropped: `destroy_keeps_pointer` | |
| the atom's rows beside them | dropped or widened: `destroy_twice`, `append_one_caller_count`; the lend: `pop_stores_freed` | existing shapes (0037) |

New groups that are no row of Part N1: the plain getter row of `stack_filter` (`byref_no_refold` fails before it);
fold rows of a negated branch in `filter_ct_claims_more`; the atom lend rows of `lend_folded` (it fails first at
`null-dereference`). Each is an existing kind of row that a test's path does not reach.

## Seen, not of Part N1 [R]
A call whose pointer result is discarded is `lifetime` ("uses the pointer after the object it points to may have
ended"), direct or through a pointer, on k1 and n2f alike (`test-mutator-e/probe-disc/d.c`: `make();` where `make`
returns `NULL` and has no contract). A false alarm a user meets; older than this session's row.

## Not done
- `viper_mutate.py` was not run over the audit's additions (their rows are the kinds above).
- Runs are from my own trees (`test-mutator-e/tree` n1f, `tree2` n2f); `$W/tests` untouched.
