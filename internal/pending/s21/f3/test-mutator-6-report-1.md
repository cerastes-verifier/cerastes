# test-mutator-6, report 1 (S21 session 1): three test pairs for the last narrowing of Commit 2

## Outcome
8 files added under build/s21/s1/cm2src/tests/memory (4 right programs, 4 wrong twins). All give their expect lines in c23 and c++20
on o11: 16 runs, 16 as expected, one at a time through S/tools/memrun. No expect line was changed after a run; nothing to report
against record 0087. --check-headers (p5 env): 16712 of 16712 ok, 0 orphan goldens. run_tests.py with Silicon and the lane: not run.

## Table (tests/memory/, prefix owning_field_loop_ left out; seconds)
| file | expect | c23 | c++20 | from |
|---|---|---|---|---|
| other_pointer.c | verified | ok 22 | ok 21 | auditor-O5 r/e6 |
| negative/other_pointer_leak.c | leak@52 (closing brace of `f`) | ok 39 | ok 40 | |
| inner_drop.c | verified | ok 14 | ok 14 | x/x7m (local) |
| negative/inner_drop_leak.c | leak@55 (closing brace of `main`) | ok 39 | ok 48 | |
| inner_drop_global.c | verified | ok 17 | ok 20 | x/x7 (global) |
| negative/inner_drop_global_leak.c | leak@52 (closing brace of `main`) | ok 43 | ok 51 | |
| stays_null_exits.c | verified | ok 9 | ok 9 | w/s2, w/s3 |
| negative/stays_null_exits_checks.c | check@36 (head after `continue`), check@54 (after `break`), check@80 (after `do`) | ok 9 | ok 9 | |

Command: `. S/p5-wt/build/env.sh; S/tools/memrun S/frozen/o11/cerastes verify <file> --std=<mode> --timeout=280` (S/test-mutator-6/run.sh;
results.txt, res/*.log). --keep-vpr on the pair-3 files: both functions have `nul_0__0` and `nul_1__0`, each assigned before the loop
and in a conjunct (S/test-mutator-6/vpr/, the c++20 run's, which wrote over the c23 one).

## Choices to know
- Pair 1: the twin differs in one line, `a.b->x = q;` -> `a.b->x = (int *)malloc(sizeof(int));`.
- Pair 2: the right programs are x7m and x7 as they were, so they allocate nothing (`g.b` is always null). "The member is set" in the
  twins is therefore one added block: `g.b = calloc`, its null test, `g.b->x = malloc`.
- Pair 3: one function with `continue` and `break`, one with `do`; added invariants `i != 0 || a.b != NULL` and `c != 2 || i == 0`, so
  that the check after the loop for `c == 2` is reached through the `break` only. s2's `goto` and `return` exits are not in it.

## Not run
- That the right programs fail without the narrowing rests on auditor-O5's runs of the source programs on p4 (e6: leak and
  invalid-free; x7, x7m: exit 3); my files were not run on p4 or the base. Pair 3 pins reachability, not the narrowing.
- Native runs: none (native-ok harness check not run). The 4 right programs pass -fsyntax-only with gcc (c2x), g++ (c++20), clang (c23).

## Corrections after a run
None.

## Files
S/test-mutator-6/list.txt: 98 files (test-mutator-5's 90 plus these 8). `git status` of cm2src/tests shows 101: the other 3 are the
deletions in test-mutator-5/list-removed.txt.
Note: --keep-vpr writes to the current directory, so my pair-3 runs left four .vpr/.map files in the worktree root W; moved to
S/test-mutator-6/vpr/. No counsel call. No process of mine is left.

## Open items
None.
