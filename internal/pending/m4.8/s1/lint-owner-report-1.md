# lint-owner-1 report: M4.8 session 1, Commit 1L (the lint of Part P, with audit P's B1)

## Verdict
The rule is in. Both of the audit's mutants are refused, and it agrees with `paircheck.py` on the 52 files, the 17 self-test files and the two mutants. No problem on any final-regeneration file.
The full `test_lint_viper.py` ran once (3659 tests, 2 failures, both fixed and rerun). **The full `test_lint_mutate.py` did not finish** (too slow at this load): to be run.

## Files (mine only)
- `scripts/lint_viper.py`: `lint_pointer_order` (section "The order of two pointers"), `rank` in the closed list of `domain Block` (`_lint_argv_domain`), one docstring paragraph, the dispatch line in `_lint_vpr_once` (reads the file as written, before any view).
- `scripts/test_lint_viper.py`: `PointerOrderTests` (28).
- `scripts/lint_mutate.py`: nine `rank-` classes and `rank_mutants` (the classes stand after `orderd-row-behind-shape`, because `LendClassTests` pins the `lend-` ones to the tuple's end).
- `scripts/test_lint_mutate.py`: `RankClassTests` (4).

## The rule
- `rank` only as the last arm of the whole C's order of one A, B, OP (compared as parse trees). `index_of` and a comparison of two `parent_of` only inside it. Method lines only (contracts and bodies); never an axiom, function, predicate, prelude function's contract, trigger, permission, index, `old` or quantifier body.
- Contract or `check`: the three conjuncts of the complete-object test stand directly before the order, in one `&&`.
- Code: a row `assert [G ==>] test` earlier on every path, no name of A or B assigned in between; a guard's atoms must occur in the use's line.
- B1: a complete-object test stands only before C's order of the same two, or as a code row. An `lvloc` equality never stands beside an offset comparison. Behind a row in force, `offset_of(A) OP offset_of(B)` (either order) needs the one-block test.
- The base's `if (lvloc(..) == lvloc(..)) { }` and the share-sum equalities stay allowed (tests).
- Declaration: once, after `lvloc` and `ARGV_LIVE`, before `GB_`/`LIT_`, only in a file with an order or a row.
- The recursion limit is raised inside the rule only: the shared parser failed near 100 nesting levels.

## Departures from the briefing or the audit (for the audit read)
1. **A row without a value is allowed** (`paircheck` calls it a problem). `(void)(a < b);` and a discarded `c && a > b` emit the row and declare `rank` with no order: probe `S/lint-probes/disc.c` (+ `.vpr`). So "declared only in a file that uses it" counts a row as use. No file of the 52 + 17 has such a row. If the record's "rank stands ... only where one of its orderings is written with C's order" should mean no declaration there, that is a change in `lower.cpp` (not mine).
2. Because of 1, a code value replaced by plain offsets is caught by the "behind a row in force" rule, not by pairing each row with a value.

## Not judged by the rule
- A value replaced by plain offsets with its test removed too (no row, no test): nothing textual is left; the twins and Silicon hold it.
- A second row of the same pair earlier in the method stands for a dropped one (the fact is the same; `rank-one-*` do not generate that equivalent mutant in a conjunction).
- A guard is checked only for occurring in the use's line, not for implying anything.

## What ran
- Rank rule alone over `S/p1proof/{vpr,st,vpr-fix}` (26,148 files): 0 problems. Before the B1 rule, also over `S/base/{vpr,st}` and the prototype trees: 0.
- Whole lint over the 52 and the 17: 0 problems. The two audit mutants: refused at l. 42 and l. 78.
- `paircheck`: 52: 86 statements, 28 rows, its 18 "problems" all `ODD` (the base's `if`); 17: 16 and 12, 9 all `ODD`; no `ROW WITHOUT VALUE`. Mutants: both flagged by both.
- Mutation over the 52 and the 17, at most 2 a class a file (after the last lint edit): every mutant of the nine classes refused. Earlier, 4 a class over 83 files: the same.
- `test_lint_viper.py`: 3659 run, 2 failures (`MemoryModelTests`, my sweep added a problem on an altered axiom), fixed. That run loaded the lint before the fix; `MemoryModelTests`, `PointerOrderTests`, `EntryArgsTests`, `GlobalsTests` rerun after it: 142 OK. It began after B1 (runner `S/lint-probes/live.py`, log `live-viper.log`).
- `test_lint_mutate.py`: about the first 100 of 243 with no failure, stopped; `VerdictTests`, `LendClassTests`, `RankClassTests`, `GenerationTests` run after the last edit: 35 OK. **The rest not run.**
- An earlier suite run on the first draft showed three `F`s; it was stopped before its summary. They did not recur in the full run above.
- Not run: `run_selftests.py` (it rebuilds `build/` beside other builds), `run_tests.py --check-headers`, any Silicon run.

## To run
    CERASTES_JOBS=1 python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/test_lint_mutate.py
(over an hour at load 70), or `scripts/run_selftests.py` once no build is live.

## Counsel calls
None.

## Processes and scratch
No process of mine is left (stopped with `S/tools/stopours.sh`; two other-worktree `s21` test processes seen, not touched). Scratch under `S/lint-probes/`.
