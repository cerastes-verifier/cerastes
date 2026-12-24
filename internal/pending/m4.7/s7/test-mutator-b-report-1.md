# test-mutator-b, report 1: Part B1's final test set and the page examples (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **B1's set passes on frozen `b1`: 873 passed, 0 failed, 0 skipped** (317 files: the 58 B1 drafts and the 259 `pred_addr_*`, `pred_place_*`, `pred_loop_*` neighbours with their twins; native-ok clang 121, GCC 121; 869 s at 6 jobs; log `S/test-mutator-b/b1-run.log`) [R]. After the two corrections below, no prediction needed another one; nothing was rerun.
- **Install set:** `S/test-mutator/B1/tests/` = 58 files (15 in `memory/`, 43 in `memory/negative/`) and `B1/DELETE.txt` (the two approved flips). `--check-headers` in `S/b1t-wt`: 13114 of 13114 ok [R]. Nothing is in `W/tests`.
- **Not installed:** `B1check/` (question 830 open); `pred_addr_reject_getter_check.c` stays and passes [R].

## Corrections (question 160)
| file (`pred_addr_loop_`) | was | is | why |
|---|---|---|---|
| `refold_kept_cell` | `permission @ L81` twice | once | the framing row ends the path; the held row does not report |
| `reject_do_while` | `call_in_annotation @ L71` | `unsupported_statement @ L74` (the `do` line) | record 0070 item 10 refuses the loop; the trailing comment on the annotation line is gone, so both modes agree |

Each has a `// Corrected (question 160)` line. Both were found by edg-backend-b and il-analyst-b; the run above is their first run in the harness.

## Dropped (in `S/test-mutator/dropped-B1/`)
`build_count_step`, `build_leak_list`, `filter_keep_block`, `jumps_continue_leak`. No `// twin:` line or other file names them [R]. Their rows have other tests (`invariant-preserved`: `nested_double_push`, `for_bound`; back-edge `leak`: `filter_drop_out`, `null_dropped`, `pop_no_free`; a jump: `jumps_break_leak`) [I]; the mutation lane settles it. B2's four are not dropped yet (with step 3).

## Page examples (`S/test-mutator/DOC/doc/modules/ROOT/examples/memory/`, B1's commit)
- `predicate_loop_reference.c`: tag `build` only (the loop function; the declarations and `push` are those of `predicate_address.c`, outside the tag). `verified` and `native-ok`, both modes [R].
- `predicate_loop_reference_error.c`: tag `source` is the whole program, as in `predicate_place_error.c`. Both modes pass in the harness (12 of 12 with the canaries) [R].
- The tool's exact output for `@@ERROR@@` in `pages_b1.py` (`S/test-mutator-b/predicate_loop_reference_error.out`, the same in both modes) [R]:
```
predicate_loop_reference_error.c:69: error: permission: calls `push`, which needs `nodes(head)`, but `head` may point to the object that holds it, or `nodes(head)` is not held here
predicate_loop_reference_error.c:69: error: permission: calls `push`, which needs `nodes(head)`, which this function does not hold
predicate_loop_reference_error.c:72: error: lifetime: uses `head` after the object it points to may have ended
predicate_loop_reference_error.c:72: error: permission: calls `nodes_dispose`, which needs `nodes(head)`, which this function does not hold
```
  The two lines at 72 follow from the same cause (the loop carries `head` with no instance, so the state after it has neither the list nor the liveness). A shorter output would need another ending for the function; I kept the natural one.
- **B2's version** (with tag `fill`, and `main` calling `fill(&head, 3)`): `S/test-mutator/DOC-B2/.../predicate_loop_reference.c`. It compiles and runs natively (gcc, clang, C23 and C++20) [R]; **not run through cerastes** (needs the B2 build).

## Left
Step 3 (B2 final, on the frozen name), step 4 (S2 tests, on your word), step 5 (mutation lane for B1; not run). `S/b1t-wt` (a detached worktree of `refs/tmp/m4.7-s7-b1` with the drafts and the two examples) is left for the lane; remove it at cleanup. No process of mine is running.
