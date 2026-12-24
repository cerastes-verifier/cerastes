# test-mutator-b, report 1: Step 1 (Part A's drafts) and the two slow tests

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. Nothing is installed in `$W/tests`. [R] = read or run this session, [I] = inferred.

## Outcome
- **Part A's set passes on `frozen/a1`, both modes** [R]: `$S/test-mutator-b/a_run.log`: 145 passed, 0 failed (49 files). Then `a_run2.log`: 71 passed, 0 failed (the 2 owning tests, the 2 smaller slow tests with their twins, and the 16 files whose header comment I changed after the first run).
- **Two audit pins are predictions, not run through the harness** (they need edg-backend-d's fix): `negative/pred_arg_reject_store_converted.c` (`rejected cerastes-unsupported_expression @ L38`) and `negative/pred_arg_reject_default_argument.cpp` (`... @ L30`). On a1 both fail as the audit says [R]: the first prints two messages at L38 (the second is "use of a variable that is not declared here"); the second is `permission` at L20, the callee's declaration line.
- **The two slow tests are smaller** (drafts in `$S/test-mutator/slow/tests/memory/negative/`): same category and message, twins untouched.

| test | before c23 / c++20 | after c23 / c++20 | expect line |
|---|---|---|---|
| `pred_addr_two_alias.c` | 113.9 / 108.9 s | 3.2 / 8.3 s | `error permission @ L101` -> `@ L73` (lines moved: only the program above got shorter) |
| `fnptr_str_compare_claims.c` | 40.2 / 116.0 s | 3.9 / 8.8 s | `error check @ L58`, unchanged |

  One run at a time of mine on `frozen/a1`; other sessions' load was 27 to 40 [R]. `pred_addr_two_alias`: the second list, the inner block, `need_one`, `need_two` are gone; what is left (`c = a`, two disposes) without the failing line verifies [R: `slow/alone/ok`]. `fnptr_str_compare_claims`: the function type takes one string parameter instead of two (session 5's remedy); the same file without the `check` verifies (8 functions) [R: `slow/out2`]. One thing for you: its twin `fnptr_str_compare.c` keeps two parameters, so the pair now differs in more than the failing line. Each `// Pins:` line says why.

## Question 160: drafts corrected (old -> new)
| file (under `tests/memory/`) | old | new | why |
|---|---|---|---|
| `negative/pred_arg_arithmetic_overflow.c` | overflow @ L58 (+ precondition) | overflow @ L67 | a second row: the callee is now `cell_put`, which asks no range of the value |
| `negative/pred_arg_arithmetic_shift.c` | shift @ L57 (got precondition and two shift rows) | shift @ L66 | `1 << i` has two shift rows; `100 >> i` has the count's alone, into `cell_put` |
| `pred_arg_assigned_source.c` and `negative/..._wrong.c` | verified; check @ L77 | verified; check @ L76 | `(void)old;` in `renew` was a `lifetime` defect of the program: `[[maybe_unused]]` |
| `negative/pred_arg_member_freed.c` | lifetime @ L84 | permission @ L84 | prediction wrong; the hand-written program gives `permission` |
| `pred_arg_pointer.c` | verified | verified | a null list disposed once through `a[1]`, for the twin |
| `negative/pred_arg_pointer_twice.c` | permission @ L99 (+ lifetime) | permission @ L103 | disposes the null list twice: no dead pointer is read |
| `negative/pred_arg_pointer_leak.c` | leak @ L113 | leak @ L117 | lines moved with its positive |
| `negative/pred_arg_reject_forms.c` | 14 lines, L94 ... L202 | 13 lines, L91 ... L190 | getter moved out; `(void)s`, `(void)p`, `void *v` (defects of the program) and unused `k` mended |
| `negative/pred_arg_reject_getter.c` (new) | - | spec_call_in_code @ L57 | the getter alone |
| `negative/pred_arg_own_initializer.c` | unsupported_declaration @ L79, L87 | @ L77, L85 | `after`'s two `(void)` reads were the same defect, hidden by the rejection; not in edg-backend-b's seven |

The `// Pre-registered ...` line of the corrected files now says they were corrected; the new ones say they are not pre-registered (I probed the hand-written forms before I wrote their expectations).

## Added
- `pred_arg_fnptr.c` (verified): `w->cb`, `v.cb`, `table[0]`, `*ph` beside `cell(c)` (records 0076 items 3, 20).
  - `negative/pred_arg_fnptr_unset.c`: `uninitialized @ L87` (the callee asks nothing of the value, so one row);
  - `negative/pred_arg_fnptr_null.c`: `precondition @ L73` (the value is the cell's);
  - `negative/pred_arg_fnptr_other_type.c`: `rejected unsupported_expression @ L76` (another contract type: "a conversion between function types is not supported", the same as the hand-written program [R: `probe`]).
- `negative/pred_arg_reject_nodes.c` (c23 only, `// c-only:`): `_Generic`, `({ ... })`, a compound literal, `sizeof` of a variable array, each `unsupported_expression` at its line (L32, L39, L46, L53). All four are refused [R].
- Audit A: `pred_arg_owning.c` (verified: `tree_expect(t, b->plain->value)` with `b->plain == t`, `t` folded at the call; `b->plain` is a plain member) and `negative/pred_arg_owning_wrong.c` (`precondition @ L51`: the node holds 4, `v == 3` asked); the two pins above. His item 4 is the fnptr pair.

## Files
- `$S/test-mutator/A/tests/` (53 files) + `A/DELETE.txt` (unchanged: `pred_reject_call_address_taken_argument.c`).
- `$S/test-mutator/slow/tests/` (2 files).
- Generators: `$S/test-mutator-b/{fix_a.py (my edits of test-mutator/tools/gen_a.py, applied),gen_a_b.py,gen_a_c.py,provenance.py}`; the predecessor's drafts as they were: `$S/test-mutator-b/A.v1/`.
- `$S/a1-wt/tests/` now holds these drafts (copied over, as briefed); do not take files from there into a commit other than through the two draft directories.
- Headers: `run_tests.py --check-headers` in `a1-wt` with all of it: 12975 of 12975 ok [R]; the positives of this set compile with gcc and clang `-Wall -Wextra -Werror` (harness `native-ok`, and `native.sh`).

## Not run
The two pins in the harness; lint; mutation lane; `run_tests.py` on anything outside the lists above; `check.sh`. No process of mine is running.

Next on resume: Step 2 (mutation lane), then 3 (Part T) and 4 (Part L).
