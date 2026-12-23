# test-mutator-e report 4 (mutation lane of str/), 2026-12-23T06:24Z

## Outcome
[R] No wrong program found. All 5 NEW groups of the str set are unkilled and have a reason; no twin added. The str set passes on sidestr's binary: 106/106 runs.

## How the lane was run: NOT the full lane (say so in any record)
The full lane is 2515 mutants at 17 s wall each at `--jobs 4` (about 3 hours). After its first slice I stopped it and ran **only what record 0067 item 10 owes**: mutants whose (class, row shape) is not in `c2/vpr`
(`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/newonly.py`; it uses `viper_mutate`'s own generator, shape, judge and Silicon run, and would skip a group once one mutant is killed; none was).
[R] Cross-check on the pred/grants lane, which was full: the same filter picks exactly its 35 NEW-shape mutants in 24 groups.
What is lost: the count of **old** unkilled groups of str/ for M4.8's list is not known. 166 mutants of three `fnptr_str_arg_*` tests ran in full before the stop (`slices-str/00.jsonl`).

| tests with `expect: error` | mutants generated | of a NEW shape | NEW groups | killed | unkilled |
|---|---|---|---|---|---|
| 32 | 2515 | 10 (all run) | 5 | 0 | **5** |

Build: copy of `sidestr/build/cerastes` (00:24 local). Base `--new-vs s4/c2/vpr`. Viper `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/vpr-str/` (90 written, 0 missing).

## The 5 groups
| groups | rows | reason |
|---|---|---|
| 3 | `fnptr_str_member_{null,no_terminator}.c`, the lend rows of `run(&o, buf)`: the member cell's value and flag permission, the liveness of `o`'s block, the liveness of the string's block | The rows of one atom fail together and the callee's `requires` demands the same permissions. [R] `probe2/str_lend_missing.c` (no `reads(*o)`) is refused `permission`; with all 39 asserts of that line removed the precondition of `f_run__1` still refuses. |
| 2 | `fnptr_str_arg_literal_offset.c` V564, the lifetime row of `f("abcd" + 1)` (`assert-dropped`, `guard-true`) | [I] A string literal is alive for the whole run, so no program can fail this row; `guard-true` only makes it stronger. |

## Checks [R]
- Whole str set (53 files with the page example, C23 and C++20) on the sidestr copy: 106/106 as expected (my `runset.py`, not `run_tests.py`).
- `run_tests.py --check-headers` on a copy of the set: 52 of 52 ok.
- Not run: `run_tests.py` on tests, the lint over this Viper, native compilers on str/ (files unchanged since test-mutator-c).

## Cleanup
The stopped lane's processes and its `/tmp/viper_mutate.3038084` are gone. I deleted my binary copies under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/` (`bin*`); the trees `mt/`, `mt-str/` name them in `build/env.sh`. No process of mine is left.
