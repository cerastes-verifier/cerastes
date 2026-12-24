# test-mutator-c, report 2: B1 + B2 with the audit's probes, and the S2 set on frozen `s2` (M4.7 s7)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. [R] = run or read this session, [I] = inferred.

## Outcome
- **B1 + B2 together on frozen `b2`: 348 passed, 0 failed, 0 skipped** (118 listed files with their twins; native-ok clang 54, GCC 54) [R: `test-mutator-c/b1b2-run.log`]. Both sets install as they stand.
- **S2 set on frozen `s2`, with its neighbours (367 files): 1168 passed, 2 failed** (one draft, both modes, a front-end warning); corrected and rerun: 2 passed [R: `s2-run.log`, `s2-rerun.log`]. No existing test failed.
- Nothing is in `W/tests`.

## B2: added from Audit B2's probes (6 files; the set is now 49 test files + the example)
| file `pred_place_loop_*` | probe | outcome |
|---|---|---|
| `goto_named` | d07 | verified |
| `goto_named_count` | d08 | `postcondition`. **Not d08's program:** the twin only says `==` where the `goto` path pushed one node less (d08 also empties `*n`, a second fault) |
| `owning_framed` | j01 | verified, native-ok (`(void)m;` and `[[maybe_unused]]` added) |
| `owning_framed_leak` | j05 | `leak` |
| `reject_list_beside` | j03 | `unsupported_statement`, text "beside the instance over `*m`, other than one more instance of the same predicate" |
| `reject_other_predicate` | i08 | `unsupported_statement`, text "an instance of another predicate than the `requires`" |

## S2 (install set `S/test-mutator/S2/tests/`: 10 in `memory/`, 41 in `memory/negative/`; `DELETE.txt` empty)
- **Added for the result rule (9):** verified `internal_result`, `internal_result_two` (the report-2 harmless program, and through two internal functions), each with a `_wrong` twin; rejected at the local: `leaves_result_arg` (`keep(cfg())`), `_global` (`gp = cfg();`), `_exported`, `_converted` (`hook = cfg;` after the definition), `_external` (no `static`). Each rejected one has a `check` that is shown false natively with its `other.c`, gcc-16 and clang-21 [R: `test-mutator-c/S2-native/`]. That they verify on the base was **not run**.
- **Corrected (question 160):** `leaves_assign_value`: `p` was only set (`set_but_not_used`); it is now read before `&s` is assigned to it. Line 14 to 15. Still false natively [R].
- Holds the approved flip `live_no_output` and the two re-pointed `twin:` lines, as before.
- `leaves_uncalled_output` is in this set as a rejection (right for `s2`); the Q834 set deletes it (report 3).

## Left
Mutation lanes of B2 and S2 (step 4, on your word): **not run**. Worktrees to remove at cleanup: `S/b2t-wt`, `S/s2t2-wt`, `S/q834-wt`.
