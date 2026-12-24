# test-mutator-c, report 1: Part B2's final test set (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **B2's set passes on frozen `b2`.** One run of the 45 files with their twins: 126 passed, 4 failed (2 drafts, both modes, both my drafts' faults); the 2 drafts corrected and rerun: all pass [R: `test-mutator-c/b2-run.log`, `b2-rerun.log`, `b2-rerun2.log`]. Positives carry `native-ok` (clang 18, GCC 18 in the run). Headers ok in the checkout (13164) [R].
- **Install set:** `S/test-mutator/B2/tests/` = 43 files (8 in `memory/`, 35 in `memory/negative/`), `B2/doc/modules/ROOT/examples/memory/predicate_loop_reference.c` (tags `build` and `fill`; replaces B1's build-only one), `B2/DELETE.txt` (the flipped `pred_place_reject_predicate_loop.c`). Nothing is in `W/tests`.

## Corrections (question 160), files `pred_place_loop_*`; each has a `// Corrected` line
| file | was | is | why |
|---|---|---|---|
| `fill_count_after`, `fill_dropped` | one error | one error, `main`'s `check` of the count removed | the check failed too; a twin fails for one reason |
| `two_places_other_count` | `postcondition` only | the same, `nodes_count(*b) < 1000` added to the `requires` | an `overflow` in the `ensures` came too |
| `pop_kept_cell` | `permission` twice | once | the framing row ends the path |
| `pop_no_store` | `permission` at the invariant | `permission` at the loop's closing brace | the held row of the back edge stands there |
| `pop_store_unowned` | `*n = q` (a parameter) | `*n = unowned()`, a declared function with `ensures(r, r != NULL && cerastes_live(r))`; two `permission` at the closing brace | `q` is a pointer that is no holder, so the loop was refused whole; without `live` the result's store is `lifetime` [R: first run] |
| `reject_do_while` | `call_in_annotation` at the invariant | `unsupported_statement` at the `do` line, no comment on the invariant line | the loop is refused whole |
| `reject_assigns_n` | `n = m` | `n = NULL`, and `n` is read after the loop | `m` was refused by the older holder rule first; the read silences `set_but_not_used` |

## Added (2; both `rejected cerastes-unsupported_statement` at the loop, both modes)
- `reject_no_pair`: the loop writes `owns(*n) && nodes(*n)`, the `requires` holds no pair. Pins the category change edg-backend-c reported (was `unsupported_annotation`).
- `reject_other_place_no_pair`: the pair over `*b` in the loop, the `requires` holds it over `*n` only. Pins the gap edg-backend-c found and il-analyst-c closed.

## Dropped (in `test-mutator-c/dropped-B2/`)
`fill_count_entry`, `pop_break_dangling`, `pop_dispose_ref`, `pop_return_dangling`. No `twin:` line names them [R]; whether a row needs one is for the lane (step 4).

## To note
- The refusal messages of the 15 `reject_` drafts and the 2 new ones were read (no Silicon, both modes; `test-mutator-c/probes/b2-rejects.txt`). Each is the rule the header names, with one exception: **`reject_address_of_n` is refused by record 0070 item 11's cell-variable text** (`&n` makes `n` an address-taken parameter), not by item 23's "assigns or takes the address of". The verdict and line are right; item 23's `&n` half seems not to be reachable by a program [I].
- B1's set was copied into the checkout (`S/b2t-wt`) but not run on `b2`: the briefing asks for B2's files and the example. The run did include `predicate_loop_reference_error.c` [R].
