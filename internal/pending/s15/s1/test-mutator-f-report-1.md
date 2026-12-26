# test-mutator-f, report 1 (S15 session 1): the mutation lane over the freeze (Parts L and C, `f2e388f863`)

W = the worktree, S = W/build/s15/s1, M = S/test-mutator-f.

## Outcome
**No survivor that would let a wrong program verify with the lowering as it is.** One **missing test**: no test of Parts L and C notices a lowering that keeps a frozen
local's permission at scope exit (the exit `exhale`s dropped); four drafts close it and go to session 2. Every other row of record 0078 item 2 has a named killer or a
stated reason: `M/rows.md`. Nothing in W was edited. No counsel call.

## What ran [R] (`M/lane/`, binary `M/bin/cerastes` = build/cerastes 091d50e9, Viper regenerated into `M/vpr`, 405 files, 0 missing)
| run | scope | mutants | result |
|---|---|---|---|
| `viper_mutate.py`, freeze-dropped/-doubled/-moved/-exit-write + exhale-dropped, c23 | 143 tests with a freeze (103 must-fail, 40 verified) | 1549 | 0 invalid, 0 base differs |
| the same, c++20 | 138 tests | 1480 | the same picture; 2 verdicts differ (`copy_wrong` freeze-doubled: lost in c++20, same in c23) |
| hand mutants (unfrozen, fz-ensures-write, exact/edge/pre-dropped), c23 | the 143 | 365 | see rows.md |
| hand mutants (unfrozen, fz-ensures-write, edge), c++20 | the 138 | 191 | no verdict differs from c23 |
| assert, clause, conjunct, bound, amount, guard classes | 10 tests, one or more per shape, c23 | 44 | 32 survivors, all deref, null and liveness rows or bounds that are not freeze rows |
| assert-dropped, the `*_keep` tests; then all exit asserts at once | 23 tests, c23 | 62 + 22 | rows.md |
| all exit exhales of frozen places dropped | 103 must-fail tests + the drafts | 103 + 8 | 103/103 unnoticed; the drafts notice |
| loop rows | 4 tests, c23 | 8 | 7 killed; `uncap` survives in `loop_reads_keep`, killed by `loop_reads` |

## The missing test (for session 2) [R]
`M/drafts/tests/memory/const_obj_local_ended.c` (verified, `native-ok`) and `negative/const_obj_local_ended_{scalar,array,member}_wrong.c`
(`error permission` at L17, L17, L22: "reads `*p` without owning it"). Both modes give exactly these (direct `verify`, expect lines written before the run); the
positive compiles with gcc 15 and clang 21 `-Wall -Wextra -Werror`. With the exit exhales dropped, all three twins VERIFY: a read of a dead `const` local.
`run_tests.py` and `--check-headers` were NOT run on the drafts (the runner empties build/vpr).

## Survivors in verified tests, each explained [R]
- `const_obj_local_loop_body.c` V203, V208 (c++20 V201, V206): the landing of the `return` in the loop body is **infeasible**: `a` is `{i, 1}` and the return is under `a[1] == 0`. The test's
  header claims a `return` out of the body; no execution takes it. The row stays covered by `const_obj_local_jumps.c`. A one-line fix for session 2, if wanted.
- `const_obj_local_owning.c` V269, `const_obj_local_struct.c` V421: dead code behind a `goto`. `struct.c` V400 too: see the tool below.

## The tool (`viper_mutate.py`; no change made)
- The commit message of `f2e388f863` says "exhale-dropped finds the call too". It does not: `EXHALE_RE` matches `exhale` lines only, and the file's own header says so. No gap: `freeze-dropped` drops the call.
- `FREEZE_SCALAR_RE` also matches the EXIT exhale of a scalar leaf in a structure with an array member (the exhales are separate there), and `behind_a_jump` misses dead code
  behind a `goto` with an `if { }` between. Both add survivors; neither hides one.
- No class makes the two faults that matter most here: "not held as const at all" and "the exit's exhales dropped" (`M/hand.py`, `M/exit.py`). For session 2 or the M4.8 list.

## Not run
The other classes beyond one test per shape; `--owed` / `--new-vs` grouping (record 0067 item 10); hand mutants of the loop rows and exit exhales in c++20.

## Machine
Lane at 4 x 3 = 12 runs through `memrun`. For about two minutes my draft probes ran beside the c++20 lane: up to about 15, over my share of 12 (under the machine's 20).
`watchdog`'s memory.log also shows samples of 13 to 14 Silicon processes during the c23 lane; I did not check whose they were. No process of mine is left (22:42Z).
