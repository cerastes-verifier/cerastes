# test-mutator report 3 (Task 3: the six lint_two_types_* files, once, timed)

Build: lane work at refs/tmp/e1e2f-j1 (5946262b), `git status --short` empty before and after. The six files in the
worktree and in the lane had identical md5 sums (checked before the run), so nothing changed since the ship.
Run 17:49 to 17:54 UTC, capped table, nothing else of mine running. Each file: one
`. build/m4.5e1e2f/box.env && scripts/box_lane.sh run work python3 scripts/run_tests.py -v <file>` (job count 6 from
the lane), sequentially. Times are the whole `run_tests.py` process (driver start, both modes, and for positives the
four native-ok compiles plus the canary), from box_lane's "run <n>s". Output files: build/m4.5e1e2f/w3/<name>.out.
Box load: `uptime` 17:39 (before, R3) 6.07; at 18:54 box clock (= 17:54 UTC) load average 4.72 / 10.08 / 10.56 (1 / 5 / 15 min).

| File | Mode | Registered row | Outcome | Time (both modes together) |
|---|---|---|---|---|
| tests/memory/lint_two_types_main.c | c23, c++20 | verified, native-ok | PASS both modes; native-ok clang and GCC PASS in both | 22 s |
| negative/lint_two_types_main_check.c | c23, c++20 | error check @ L30 | PASS both | 29 s |
| negative/lint_two_types_main_index.c | c23, c++20 | error out-of-bounds @ L32 | PASS both (one row, as predicted) | 24 s |
| tests/memory/lint_two_types_atoms.c | c23, c++20 | verified, native-ok | PASS both modes; native-ok PASS (clang, GCC; both modes). Two atoms over two global arrays in one contract is accepted | 42 s |
| negative/lint_two_types_atoms_post.c | c23, c++20 | error postcondition @ L41 | PASS both | 53 s |
| negative/lint_two_types_atoms_call.c | c23, c++20 | error precondition @ L49 | **NOT DECIDED: over 120 s, stopped.** The c23 `cerastes verify` had run 2:19 (Silicon and 16 z3 processes busy) when I killed it (run_tests.py, `cerastes verify` and Silicon in lane work, nothing else; the lane has no process of mine left). The out file is empty. The c++20 mode never started | > 139 s, killed |

Over 60 s: only atoms_call (the one stopped). Nothing else exceeds 60 s. Positive atoms.c is the control of atoms_call and
atoms_post, both verify (positive PASS; post PASS), so atoms_call's one edit (main writes `gq[1].a[0] = 7;` before
`bump_both();`) is what makes the run slow, not the two-atom contract: the failing consume of a precondition with two
quantified `owns` atoms over arrays of structures, followed by the path's continuation, is the cost.

No expect line or program was changed; no rerun made (the program did not change). Registered rows that did not
decide: only atoms_call's `error precondition @ L49`.

## For the orchestrator (no change made)
Fail closed (a test that does not finish is not a pass). My suggestion, if you want atoms_call in the six: replace the
caller-side twin by a smaller program, e.g. a callee with only `owns(gq)` or only `owns(gr)` in a contract whose requires
`main` violates, so one atom is consumed at the failing call (the edit stays one statement in main), or the twin's
failing function kept and `bump_both`'s contract cut to one global with a second small function for the other.
Alternatively, `tests/long/` with a short default-tier twin (question 285) is not warranted for a Part W lint test. I will
write it and run it once if told; I have not touched it.
