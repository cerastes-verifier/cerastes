# test-mutator-c report 2: the mutation lane for Parts A and T, two pins, the member-place drafts (question 827)

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. Nothing is installed in `W/tests`. [R] = run or read this session, [I] = inferred.

## Outcome
- **No new row of Part A or Part T is owed a twin.** Both commits change the encoder and `check.cpp`, not `lower.cpp` [R: commit file lists]. The five (class, row shape) groups that the tool calls NEW each have a reason below.
- **Member places (827):** 7 drafts added. The whole S823 set (27 files, 54 runs) gives 0 differences on the 827 build [R].
- **No earlier draft of mine pins a member place as accepted.** The one member-place draft of report 1 is a rejection (see below).
- 2 pin drafts in `test-mutator/pins/tests/`.

## The lane
`scripts/viper_mutate.py`, `--rows expected`, 4 at a time through `memrun`; kept Viper by `regen_vpr.py` from `W`'s committed tests with `frozen/a2` and `frozen/t1`. Logs `$S/test-mutator-c/lane/{a2,t1}.{jsonl,summary.txt,owed.md}`; "new" is against `$S/s2/vpr`.

| part | tests | valid mutants | killed | survived | invalid | unkilled NEW groups |
|---|---|---|---|---|---|---|
| A | 14 (one per category, 11; plus the case block, the owning world, the function pointer) | 311 | 29 | 282 | 0 | 4 |
| T | all 9 `error` tests | 282 | 89 | 193 | 0 | 1 |

Survivors are mostly rows that share the twin's C line and do not fail in it. Every test kills at least one mutant except one [R: jsonl]:
- `fnptr_tab_param_reads_write.c` (54 mutants, none killed): several rows at L74 carry the same message. The base run reports Viper line 693 [R: direct Silicon]; with any one row dropped another of them reports the same category at the same C line [I: rows 694, 699, 700 of the map carry the same reason]. Not a missing twin: the lane cannot see a row behind a second failing row.

### The five NEW groups
| part | group | reason |
|---|---|---|
| A | `bound-widened` on the callee's `requires` over the reader's local (`argument`), 16 mutants in 8 tests | an existing row (the call's precondition); new only by the local's name. No twin was at the boundary: **closed by the draft `pred_arg_arithmetic_precondition_edge.c`** (argument -1001; its lane kills the lower-bound mutant [R: `lane/edge.jsonl`]) |
| A | `exhale-dropped`, the scope exit of a nested struct local (`pred_arg_member_wrong.c`) | record 0038's row, not Part A's; new by the struct's type |
| A | `assert-dropped` and `bound-widened` on the overflow row of `-i * 2000` (`pred_arg_arithmetic_precondition.c` L64) | the row holds there (`i < 100`): that test is about the precondition. The overflow at an argument is pinned and killed by `pred_arg_arithmetic_overflow.c` (assert dropped: `lost`) |
| T | `bound-widened` in the conditional that guards the read of `t[k]` (`fnptr_tab_param_promise.c`, V693) | the guard of a definedness read with `k` already in range; the same row dropped is killed by the same test [R] |

## Pins (`test-mutator/pins/tests/memory/negative/`, `DELETE.txt` empty)
- `pred_arg_reject_tree_read.c`: `rejected cerastes-unsupported_expression @ L44`, both modes [R, `frozen/a2`]; message "use of a variable that is not declared here". The same program with `struct tree* a = b->plain;` written by hand is `verified` [R, C23].
- `pred_arg_arithmetic_precondition_edge.c`: `error precondition @ L31`, both modes [R].

## Member places (question 827), `S823/tests/memory/negative/static_local_ext_member_place_*.c`
All `rejected cerastes-unsupported_declaration` at the `static` line.

| file | from | on `frozen/s3` (before 827) | native |
|---|---|---|---|
| `_later_leaf` | `b4` | verified | 5, the check says 3 |
| `_array` | `b3` | verified | 5 |
| `_fn_type` | `b5` | verified | 5 |
| `_nested` | `b7` | verified | 5 |
| `_reads` | `b13` | verified | `a != b` is 0 |
| `_one_member` | `p01` | `check` (sound, correctly not provable) | not run |
| `_scalar` | `p02` | `check` | not run |

- `_nested` differs from `b7`: `b7`'s member of an unnamed struct type is refused in C++ (member type, M7) [R], so the inner struct has a tag. It keeps both modes; `verified` on `frozen/s3` in both.
- **Report 1's `static_local_ext_same_type_later_member_place.c` now fails for two reasons** (823: two addresses; 827: member place). Its `Pins:` line says so. It adds nothing over `_later_leaf` and `same_type_later_member`: I would drop it; kept until you say.
- **The array condition of 827 has no program** [I]: an array pointee on the result itself needs a pointer to array, which is refused as unsupported, so every program with an array pointee is at a member place and refused by that. `_array` pins the form, not that condition.

## The build run
`$S/test-mutator-c/bin827/cerastes`, a copy of `$S/s3-dev/build/cerastes` (sha256 624841f0...). `part-s823b.patch` appeared after the run (22:54:08 local); the binary is unchanged since 22:46:57 [R]. Logs `$S/test-mutator-c/s827/`. Headers 13017 of 13017 ok with `S823` and `pins` overlaid (overlay deleted). Native compiles (gcc `-Wall -Wextra -Werror`) of the new drafts: clean.

## Not run
The lint, `run_tests.py`, `check.sh`; the second mode of the lane (the tool mutates one mode per test); mutants of the 827 code (il-analyst-d's).

## State
No process of mine is running. Files changed: only under `build/m4.7/s6/`. Generator: `test-mutator/tools/gen_823.py <W> <S823/tests>`.
