# il-analyst report 3: Part A step 2, `selftest_cases90.inc` (16:58 to 17:25Z, 2026-12-23)

**Done: 38 `s12_*` cases, self-test 0 problems, 38/38 through Silicon with all errors compared, the new lint clean on all 38. No `lower.cpp` change.** One finding, not S12's (below).

## Files [R: `git diff HEAD --stat`]
`src/viper/selftest_cases90.inc` (new, 780 lines, `git add -N` done), `src/viper/selftest.cpp` (+2: the include after `selftest_cases79.inc`, `define_s12_cases()` after `define_s16c_cases()`).
`scripts/format.sh --check`: 147 files conform.

## Counts for the others
- **`VIR_CASES_MIN` (`scripts/check.sh` 164): 4890 -> 4928** (edg-backend's file). Rejection cases unchanged (1418).
- `scripts/test_run_tests.py`: **no change needed** [R]: its only count pins are `VIR_CASES_FLOOR = 2448` (line 4294, a lower bound; by `git log -S` not raised with later case files) and the fake fixture at 4622.

## How a case checks text
`s12_shape`: exactly one method has a landing; each `goto l_ret__<k>` is inside a `while` at a stated depth, in order; no `goto l_end` inside a `while`; `label l_ret__1..n` follow one `goto l_end`, in order, each landing ends in `goto l_end`, then `label l_end`; a landing holds no `goto`/`label`/`while`; stated substrings stand in each landing in order, others are absent; some lines must stand inside a `while` (value in place).
**Vacuity twin** (`*_vacuity`): `ensures(false)` last, so every `return` reports it, those in a loop from their landing (stronger than `check(false)` before the `return`: it shows the joined state at the landing is not inconsistent).

## The cases (name: the one reason). Each pair = verifies + vacuity twin (errors at every `return`)
| Case | Reason | Outcome |
|---|---|---|
| s12_block_in_frame | the defect: a block the loop does not name | verified; twin 2 |
| s12_depth_two | the edge leaves two loops | verified; 2 |
| s12_predicate_loop | a predicate (list) loop carries instances only; fold on demand in the landing | verified; 2 |
| s12_void_fallthrough_rows | a `void` function's own end rows precede the one `goto l_end` | verified; 2 |
| s12_three_returns | three labels in two loops, lowering order | verified; 4 |
| s12_do_while | `do ... while` (`while (true)` with exit test) | verified; 2 |
| s12_for_switch | `for` + `switch`: switch jumps are not returns, two landings | verified; 3 |
| s12_do_once_in_loop | `do{}while(0)` inside a loop: lands | verified; 2 |
| s12_do_once_outside | control: outside every loop, today's text | verified; 2 |
| s12_literal_holder | literal groups' rows in the landing | verified; 2 |
| s12_ro_global_holder | read-only global's rows in the landing | verified; 2 |
| s12_array_of_structs_scope | array exit rows in landing 1, none (no `exhale`) in landing 2 | verified; 3 |
| s12_struct_result | result leaves in place, rows land | verified; 2 |
| s12_return_a_call | the call and `res :=` stay in the loop, no call in the landing | verified; 2 |
| s12_noreturn | `assert false` of the `return` is the landing's row (no twin: it fails itself) | noreturn error at the `return` |
| s12_struct_local_array_member (+_kept) | `t__<n>` in a struct local's scope exit; twin: a callee kept `s.a[1]` | verified; 2; kept: `lifetime` on the row over `t__3` |
| s12_guarded_array_block (+_uninit) | guarded `owns_block` of a block with an array member, guard false for NULL; twin: `a[1]` unwritten | verified; 2; uninit: `uninitialized` on the rows over `t__9` (fall-through) and `t__5` (landing) |
| s12_reads_output (+_unheld) | `out_<n>` of a partnerless `reads`; twin: the loop's `return` gives `&h` | verified; 2; unheld: `permission` on the `if (... out_0 > none ...)` row in the landing |
The advisor's ruling is met: each failing twin's error stands on a row that reads the local (lines read in the `.vpr`), and the guarded case has a NULL path.

## Evidence [R]
- Self-test (`build/cerastes-vir-selftest`, `st5/`): "4928 lowering cases ... 1418 rejection cases checked, 0 problems".
- Silicon: `il-analyst/run_s12.py` (run_tests' `parse_header`/`run_silicon`, one at a time under `memrun`): `silicon-s12.log` "38 files, 0 with problems" (predicate pair rewritten after, rerun: 2 files, 0 problems).
- Lint: `CERASTES_JOBS=1 python3 scripts/lint_viper.py s12_*.vpr` -> "lint_viper: 38 files clean". **Caveat:** the working-tree lint at md5 f2316bcbba42c193c7b32b9335a612e7; lint-owner's report 2 was not there yet.
- Old cases unchanged: `unland.py base/st <non-s12 outputs>`: "identical 9706; proved by inversion 37; refused 0; listed and not proved 0".
- **The text checks can fail:** self-test linked with the base `lower.cpp` (side objects, shared build untouched): 36 problems, exactly the 36 cases with a landing ("not exactly one method has a landing"); the two `do_once_outside` pass on both.
- The record's cut edges (`call()`, `result_splits`): nothing in these texts contradicts them.

## Finding (pre-existing, not S12's; for the orchestrator)
A first version of the predicate case had `requires`/`ensures` `list(n)` beside `owns_block(q)` with `q` an unrelated `int *`. `check_program` accepts it (its message names record 0071 item 4: "a list instance stands beside an unguarded plain block site over a parameter or the result only") and Silicon verified it, but the lint refuses it, **the base lint too** (`git show HEAD:scripts/lint_viper.py`, 14 problems): "an atom beside an instance in the `requires` of a method: `acc(p_q__1.v_int)` (an instance holds its block's cells ...)" and "a liveness permission ... that is no unit's own". Fail closed (only a test-suite lint, never a user verdict). I replaced the shape with `owns_block(s) && list(s->head)`, which the lint reads. Home: a line in `internal/notes/m8.md` if wanted. A C test of the first shape would fail `check.sh`'s lint.

## Processes
None of mine is left.
