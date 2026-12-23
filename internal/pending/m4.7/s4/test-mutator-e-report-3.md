# test-mutator-e report 3 (747 in part-d-tests; mutation lane of pred/ and grants/), 2026-12-23T05:53Z

## Outcome
[R] The six files are fixed and the grants set passes on side722's binary. The lane over pred/ and grants/ finds no wrong program; all 21 NEW unkilled groups have a reason; no twin added.

## The six files (part-d-tests/)
- `CERASTES_ENSURES(true)` on each body-less helper, same line: `pred/.../fnptr_node_bodiless{,_untested}.c`, `grants/.../fnptr_grant_list_holder{,_claims}.c`, and the two renamed ones.
- Renamed: `fnptr_grant_no_contract.c` -> `fnptr_grant_empty_contract.c`; `negative/..._no_contract_claims.c` -> `..._empty_contract_claims.c`. The `// twin:` line of 10 other grants negatives follows.
- `Pins:` lines and both FLIPS.txt updated. Originals: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/pd-orig/`. test-mutator-c's generators (`gen_grants.py`, `gen_pred.py`) still write the old text: do not rerun them.
- [R] grants set (28 files) + the two node files, C23 and C++20, copy of `side722/build/cerastes` (00:30 local): 60/60 runs as expected (my `runset.py`: categories and lines exact, no warning; not `run_tests.py`).
- [R] clang-21 and gcc-16 -Wall -Wextra -Werror on the positives of both sets: silent. `run_tests.py --check-headers` on a copy of the two sets: 88 of 88 ok.

## The lane [R]
Tree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/mt/` (the two sets plus the twins that live in W), Viper `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/vpr-pg/` (124 written, 0 missing), `--new-vs s4/c2/vpr`, 8 jobs, no sampling. Results `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/slices-pg/*.jsonl`, groups `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/owed-pg.md`.
| tests with `expect: error` | valid mutants | invalid | groups | unkilled | NEW unkilled |
|---|---|---|---|---|---|
| 38 | 518 | 1 | 142 | 118 | **21** |
The other 97 unkilled groups have a shape that occurs in `c2/vpr` (M4.8's list).

## The 21 NEW groups
| groups | rows | reason |
|---|---|---|
| 1 | `fold nodes(n)` in the four `fnptr_pred_callbacks_*` tests, `guard-true` | The mutant makes the row stronger: no wrong program passes through it. |
| 6 | `fnptr_node_payload_untested.c` V433-V441, give-back rows at `return o->cb(x)`, `guard-true` | Stronger rows, the same. |
| 6 | the same rows, `assert-dropped` | One cell's permission, flag, offset and liveness rows fail together with one category and line, so one dropped row changes nothing. [R] `probe2/payload_freed.c` (`free(o); return x;`) is refused `permission`; with all 37 asserts of that return removed Silicon still refuses at the `fold`. |
| 7 | `fnptr_grant_file_read_untested.c` V136-V148, the lend rows of `f->sops->size(f)`, `assert-dropped` | [R] `probe2/lend_missing.c` (no read of `f->pos`) is refused `permission`; with all its rows of that call removed, the precondition of `fnptr_call_2` refuses. |
| 1 | the same test V174, return row of the borrowed `reads(*f->sops)`, `assert-dropped` | [R] `probe2/giveback_lost.c` (`f->sops = other;`) is refused `permission`; with all rows of that return removed, the method's postcondition refuses. |

So these rows carry the message and the C line; the Viper statement after them (`fold`, the callee's `requires`, the `ensures`) demands the same permission.
I added no twin for the three probes: none would kill a single-row mutant. [I] `giveback_lost.c` would be a reasonable must-fail of its own if you want one.

Not run: `run_tests.py` on tests, the lint over this Viper.
