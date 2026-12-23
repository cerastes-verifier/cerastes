# test-mutator-d report 3 (M4.7 session 2): the frozen run on x2 (06:3xZ 22 Dec)

## Outcome
[R] Frozen run (snapshot x2 `1fecbadf`, `frozen/x2`, `-v -j 2`, `test-mutator-d/run-x2.log`, files
`run-x2.files`): 379 files, **1227 passed, 16 failed (8 files)**, exit 1. **No wrong program verified; no `internal`
error, no exit 3.** The stop tests hold: `reads_hand_out` reports its `check` (the c++20 failure was a front-end warning
only), `address_arg_reads` passes. **No line of a test committed in bd865404 moved** (every other `fnptr_*` passes).
7 of the 8 are faults in the test programs, corrected (no expected category changed); **1 is a new false alarm and needs
your decision.** Run once; the corrected files were then verified one by one on the same binary (`recheck.py`,
`recheck.log`: 22 runs, 0 differences, warnings counted), not through `run_tests.py`.

## Decision needed: `static_local_ext_loaded_not_handed_out.c` (+ `_checked`), left as they are, still failing
A correct program, verified on frozen Commit 1 [R], is now `permission` at `get`'s declaration (L15): "the contract of
`get` returns `s` and `**r` as owned places, but they may be the same object". `s` is handed out by nobody. It hits any
declared-only function with an owned place reached through a load whose type is that of an escaped `static` local.
Record: 0045 item 5's pairwise row; item 8 exempts block rows only, and its "beside one nobody hands out it has the atom
as before" does not hold for a loaded place. `_checked` shows the same row beside its `check`.
- (a) pin it as a limit: the positive becomes `negative/..._false_alarm.c` (`error permission @ L15`), `_checked` is
  deleted, `reject_loaded`'s `twin:` moves to `loaded_other_type.c`.
- (b) lowering: draw no pairwise row between an implicit `static` atom and a loaded **output** atom of a method without a
  body. [I] sound: a handed-out local of that type is refused by (C), so what remains is a local nobody else holds.
I recommend (b) if il-analyst can do it before the commit (the tests then stand unchanged), else (a).

## Corrections (program faults; question 160)
| File(s) | Reported | Reading | Program now |
|---|---|---|---|
| `fnptr_ext_owning_old_block_free`, `static_local_ext_owning_old_block_free` | `invalid-free` (expected) plus `lifetime` on the next line | both true: where the call changed nothing, `free(t)` leaves `cache` dangling and the next line reads it (edg-backend-c's script showed the first error only) | `cache = NULL; return 0;` after the `free`: one `invalid-free` |
| `formal_no_output`, `formal_hand_out` | `pointer-comparison` at `p != &n` | a parameter only `live` may be one past an end | `requires(cerastes_reads(*p))`. **The claim is then vacuous** (no caller can pass `&n`): it pins the by-type rule only. The advisor's `if (p != &s) abort();` example cannot be written with `live` |
| `reads_no_output`, `reads_hand_out` | front-end warning 550, `x` never used (c++20) | test fault | `return x < 0;` |
| `owning_not_handed_out_pointer_dropped` | front-end warning 550, `c` never used | test fault | `if (c != NULL) { c = NULL; }` (the `leak` line moved with it) |

## New tests (verified on x2, both modes)
- `loaded_other_type.c` (+ `_checked`): the accepted side of (C) through a load.
- `two_handed_out.c` (+ `_checked`): two handed-out `static int` beside one declared-only output (f01's shape with
  `get`). f02's shape is `two_counters` (passes).

## Times [R]
- Over 60 s per file (both modes): only `negative/static_local_ext_owning_not_handed_out_dropped.c`, 74.7 s (37.9 +
  36.9). Next 53 to 58 s: `owning_field_cover*` (3), `fnptr_invariant_designator*_broken` (2), `nested_leaf_checked`.
  No single run over 38 s. Load average 13 to 37 (other sessions and the audit), so upper values.
- `f01` 4.5 / 4.8 s, `f02` 5.5 / 5.1 s (c23 / c++20): verified. `i01`: **verified in 265 s** (c23, load 10 falling to 7),
  under the 300 s limit but over 120: `pending-probes/i01_owning_both_correct.c` + `.x2.log`.

## Also
- `init_state`: the message names the local, the call-back and the way out [R]: "passes the address of the `static` local
  `st`, or of a part of it, to `init_state`, which may call back into this file and change it: it cannot be given to it
  under `owns` or `reads` (declare `st` at file scope, where a contract names it)"; same for `look` and `init_int`.
- Doc examples pass on x2; the console line is unchanged: `static_local_callback_error.c:17: error: check: this `check`
  may not hold`. `check_doc_examples.py` is OK now (the page includes both).
- Tree now: `files.txt` (65 test files written by me) plus the two `old_block_free` fixes, hashes `final.sha256`; headers 11353 of
  11353; `check.sh`: 260 compiles, 0 failures, 0 cross-file problems. No process of mine is left.
