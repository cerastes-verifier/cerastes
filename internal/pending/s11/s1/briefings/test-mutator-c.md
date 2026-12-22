# test-mutator-c (S11 session 1): the triage of the mutation lane

Read first `$S/briefings/common.md`; record 0067 items 2, 9, 10 (what a survivor is, what a part owes);
`$S/test-mutator-b-state.md` and `$S/test-mutator-b/prereg.md` (house style, what each new test pins). You own `tests/` from now
on. Role `test-mutator-c`: report `$S/test-mutator-c-report-1.md`, state `$S/test-mutator-c-state.md`, scratch
`$S/test-mutator-c/`. Commits 1 and 2 are in (HEAD `b9c66632`); the full check runs on the box at that commit: a twin of yours is
committed after it and run on its own.

**The lane:** `viper_mutate.py` over the 35 new must-fail tests of both commits, on Commit 2's Viper (`$S/lane/vpr`), 394
mutants; results `$S/lane/all.jsonl` (the last file's mutants may still come: the orchestrator adds them), the owed list
`$S/lane/owed.md`: **29 new, unkilled (class, row shape) groups** (`--new-vs $S/base/vpr`).

**For each new group:** either a twin that fails at exactly that row (killing it: a must-fail test whose expected error is that
row's; both modes; pre-registered in `$S/test-mutator-c/prereg.md`; run once on `$S/frozen/b1` through
`$S/tools/wrap_run_tests.py`, `--jobs 1`), or a stated reason why the row is redundant (another row of the same statement always
fails with it, at the same line with the same category; name that row and show it with one mutant pair) or is an older row in a new
spelling (name the older test that kills it). Think first about the groups that are S11's own: the framing asserts and read chains
with `!tk` (Audit LA's rule covers their text; is there a twin for the framing row itself: a user invariant that reads a cell the
loop does not hold beside an array?), the back-edge flag, value and range rows of a place beside a null root
(`heap_loop_null_root_assigned_freed.c`), the back-edge leak row there, the written site's rows (line kind 5: Audit A's N4 says no
program fails on that row alone). The rest are the read rows of a `check` (null, permission, uninitialized) in a new spelling.
**Bounds:** at most 8 twins and 90 minutes. Verifier share: 1 run (2 if `pgrep -c java` shows 8 or fewer). At the end mutate only
your twins' Viper for the groups they claim to kill (at most 40 runs, one at a time), and `run_tests.py --check-headers`.
Report: a table (group, twin or reason, evidence), the files added.
