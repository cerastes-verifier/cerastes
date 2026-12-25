# test-mutator-b, report 5: Audit C's tests (S14 session 1)

**Outcome: done. Nine new test files, all as expected on `frozen/c1` (copy in `test-mutator-b/c1bin`, c23 and c++20, 4 at a time); two of them are in `$W`. `--check-headers`: 13612 of 13612 ok, 0 orphan goldens [R].** The C set was rerun with the new ones (32 runs of it and the K pair, 125 s wall, then 6 reruns): all its earlier files stand.

## Part C drafts, `test-mutator/C/tests/memory/` (Commit 2; not in `$W`) [R]
| File | Outcome | Twin |
|---|---|---|
| `negative/own_walk_reject_cond_goto.c` (r_all L11) | `rejected cerastes-unsupported_statement` at the loop | `own_walk_cond_next` |
| `negative/own_walk_reject_cond_other_node.c` (r_all L27) | the same | `own_walk_cond_search` |
| `own_walk_cond_payload_reset.c` | verified | (positive) |
| `negative/own_walk_cond_payload_freed.c` | `permission` at the loop's brace (the give-back) | `..._reset` |
| `negative/own_walk_limit_cond_step_advanced.c` | `permission` at the `for` | `own_walk_for_step` |

- `eat` has `CERASTES_ENSURES(r, r)`. Audit C's `w_payload2.c` lacks it: its `a` is three errors (`invariant-preserved`, `leak`, `permission`), and its `b` ("ok: reset") does not verify either [R: `audit-c/out/w_payload2.c.log`], since the loop may go on after `eat` freed the data.

## K pair, in `$W/tests/memory/` (and in `test-mutator/K/`)
- `own_walk_second_under_if.c` (verified, a cursor of its own); `negative/own_walk_limit_second_under_if.c`: `lifetime` at `p = h`, `permission` at the second loop's invariant. My first guess was the `while` line; corrected before it was moved (question 160: an entry row stands at the invariant).

## `own_walk_return_freed`
Left as a program. Its `Pins:` now says its category and line are the same without the `return`'s give-back, that `own_walk_block_freed` tells the two apart, and that `own_walk_return_before_place` fails without it (in `$W`, the draft and `gen_neg.py`). A variant that differs would need a list the function does not hand back, whose positive cannot then return early.

## Open
The eight slow files (re-time on the depth build). The C and KEEPS sets are not in `$W`. No run through `run_tests.py`.

## Counsel calls: none. Processes: none left.
