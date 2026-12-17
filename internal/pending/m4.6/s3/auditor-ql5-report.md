PASS (0 blocking). QL4's two blocking items are closed; no corpus row refused; the harness change leaves a started process alive in no probe and touches no verdict code.

# Closure check QL5: the lint after lint-owner-6 and the harness after test-mutator-15 (ql4 ee015f73 to ql5 1847e0e2)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, A = `W/build/m4.6/s3/audit-q` (HEAD 1847e0e2 =
`refs/tmp/m4.6-s3-ql5`; its `lint_viper.py` and `run_tests.py` have the sha256 of W's: 2d880551..., aa2d2d54...; `viper_mutate.py`
c014415f..., unchanged), Q5 = `W/build/m4.6/s3/auditor-ql5` (all my scratch), Q4 = `W/build/m4.6/s3/auditor-ql4`. Every lint run was
the lint as a library, `CERASTES_JOBS=1`, bytecode off. No Silicon run. Time: 02:16:16 to about 02:27 UTC of the 15 minutes.
Marks: [R] read in code or output I produced, [I] inferred. The advisor was not called.

| bound | answer |
|---|---|
| QL4 item 1: `qa_prior_quant_guard_ternary.vpr` | **closed [R]**: REFUSED at rows 73 and 74 ("the prior's quantifiers are conjuncts of their own ...") (`Q5/gen_q5.log`) |
| QL4 item 1: a `?:` in a guard on the `f__wf` paths | **closed, none admitted [R]**: QL4's `qf2`, `qa2`, `qf1` REFUSED; my 11 variants on the framing rows REFUSED (list below); a loop row of the corpus with its prior's quantifier under the guard REFUSED (`Q5/loop2_q5.log`) |
| QL4 item 2: H5c, H5d | **closed [R]**: the reader is ALIVE in both after SIGTERM to the harness; the harness exits 143 (`Q5/h/h5c.log`, `h5d.log`) |
| the lint refuses a row in `m2/vpr` or `base/vpr` | **none [R]**: 1337 files with a user quantifier or an `hvq_` row, 0 refused (`Q5/corpus_ql5.log`, 167 s); plus the 188 + 188 files outside that pattern that hold a line with `?`, `==>` and `forall` (the only text the new rule can read differently), 0 refused (`Q5/scan_q5.log`) |
| the harness change makes a failing test pass | **no [R, the diff]**: it touches `kill_process_tree`'s own-pid branch, one module variable, `install_stop_handlers` and docstrings (`A/scripts/run_tests.py:2593`, `:2607-2608`, `:2674`, `:2701-2705`); no verdict or expectation code; the two test files only gain lines (numstat 54/0 and 66/0) |
| the harness change leaves a process it started alive | **not in any probe [R]**: H5f: with the inherited reader present, the harness's untracked child and its tracked tool are both DEAD after SIGTERM, the reader ALIVE (`Q5/h/h5f.log`). By reading [R]: the `ps` that reads the table is not in the set (`:2535`); the install is the first statement of every `__main__` that calls it (`run_tests.py:3668`, `viper_mutate.py:873`, `mutate.py:2133`, `regen_vpr.py:179`, `rejections.py:431`), so no tool exists yet; tracked tools go through the other branch, which has no filter (`:2594-2598`, `:2688-2689`) |

## Blocking

None.

## What I ran

1. **The lint, QL4's 21 probes under ql5** (`Q5/gen_q5.py`, `gen_q5.log`) [R]: 17 REFUSED, 4 CLEAN. The 4 clean ones are those QL4
   said must stay clean: `q0_faithful_touch` (faithful), `qb_prior_false_conjunct` and `qe1` (the deferred content class),
   `qf3` (the `?:` inside a parenthesis, which Viper reads as the lint does). The two that were CLEAN at ql4 and should not be,
   `qa` and `qf2`, are REFUSED.
2. **New guard variants on rows 73 and 74 of `m2/vpr/tests/memory/negative/forall_not_converse_unframed.c.c23.vpr`** (`Q5/p/r*.vpr`) [R].
   All REFUSED: `ra` (`true ? false : true ==> Q`), `rb` (each operand in its own parenthesis), `rc` (`&&` then `?:`), `rd` (the `?:`
   after a first `==>`), `re` (double wrap), `rf` (`!false ? ...`), `rg` (over a formal), `rh` (the prior is only the guarded
   quantifier), `ri` and `rj` (the guard on the row's conclusion, wrapped and bare), `rk` (the `?` inside `[...]`), `rn` (tabs).
   Controls CLEAN: `r0` (faithful), `rm` (guard `true`), `rl` (guard `(true ? false : true)`).
3. **`split_guard` directly** [R]: strict gives no quantifier for the guards `true ? false : true`, `(true) ? false : true`,
   `true && true ? false : true`, `true || true ? false : true`, `!true ? false : true`; it keeps `(true ? false : true)` and `true`.
4. **A loop row** (`Q5/loop2_q5.py`; `m2/vpr/tests/long/memory/insertion_sort_array.c.c++20.vpr:86`, an `invariant` whose prior holds a
   quantifier conjunct) [R]: control CLEAN; the conjunct under `(true ? false : true ==> Q)` and under the bare form REFUSED at the
   row; under `(true ==> Q)` REFUSED too (a loop prior takes no guarded quantifier at all, as lint-owner-6 reported).
5. **The corpus** [R]: `Q3/corpus_ql3.py` on `m2/vpr` (789 files) and `base/vpr` (548): 0 refused. That pattern leaves out files
   without a user binder, so `Q5/scan_q5.py` took every file with a line that holds `?`, `==>` and `forall` (842 and 601 files;
   8255 and 5006 lines), linted the 188 + 188 of them the pattern leaves out: 0 refused; in those runs `split_guard` was called
   strict 2744 times and differed from the plain reading 0 times.
6. **The harness** (`Q5/h/`, QL4's `psub3.sh` and `psub4.sh` rewritten against A at ql5 with my own copy of the stub) [R]:
   - H5c: `stub ready: inherited [1604127]`; reader 1604127, parent 1604125 = the `python3`; SIGTERM to 1604125 alone: the
     harness is gone with status 143, **the reader is ALIVE**.
   - H5d (under `bash -c`): `inherited [1604163]`; **the reader is ALIVE**.
   - H5f (the stub also starts `sleep 366` untracked and `sleep 367` through `start_tracked`): reader ALIVE, untracked DEAD,
     tracked DEAD, status 143.
7. **Tests in A** [R]: `test_run_tests.py NothingLeftBehindTests`: 50 tests OK, 75.0 s (`Q5/nlb-tests.log`; was 47);
   `test_lint_viper.py QuantifierReRead3Tests QuantifierReRead2Tests`: 17 tests OK, 24.4 s (`Q5/lint-tests.log`; was 14).

## Noted for the next session (none blocking, none hunted for)

1. **Where `ps` cannot be read at the install, the set is empty and a stop kills the inherited reader as before**
   (`A/scripts/run_tests.py:2705`, `process_table` returns `[]`). Read, not run. test-mutator-15 says so in its report.
2. **The set is never refreshed, and its safety rests on the harness never reaping a child it did not start.** That holds by
   reading [R]: the only reaping calls in the five scripts are `os.wait4(pid, ...)` on a named pid (`run_tests.py:2637`,
   `viper_mutate.py:483`) and `subprocess`'s own. Not covered [I]: a harness launched with SIGCHLD ignored, where the kernel
   reaps for it; an inherited child that has exited then frees its pid, and after a wrap of the pid space (`pid_max` 4194304
   here) an untracked child of the harness with that pid would be left alive at a stop. A tracked tool would still be killed.
   It is QL2's note 11 (pid reuse) again; not run.
3. **`victims -= _INHERITED_CHILDREN` at `:2608` cannot fire** [I]: an inherited child is a child of the harness, never of a
   victim, so the descent does not reach it. Defence only; the weakening test-mutator-15 reports removes both filters at once,
   so this line alone has no test that fails without it (not run by me).
4. **Only SIGTERM was sent** in H5c, H5d, H5f. SIGINT and SIGHUP go to the same handler (`:2708-2710`) [R, read]; not run.
5. **The install now reads the table before it routes the signals** (`:2705` before `:2706-2708`): a stop in that window (one
   `ps`, at most `PS_TIMEOUT_S`) takes the default action. Nothing has been started then, so nothing is left behind [I].
6. lint-owner-6's two surviving mutants (`guarded` not strict; the conclusion test not strict) are redundant by its own account;
   `ri` and `rj` above are refused, but I did not rerun the mutants, so which rule refuses them is not established by me.
7. QL4's should-fix 3 (six callers that turn the flattening's `ValueError` into "one part") and should-fix 4 (the group kill
   after the table read) are not in this diff and were not looked at again.

## Reproduced

- QL4's item 1: `qa` and `qf2` REFUSED under ql5; 11 more guard forms REFUSED; 3 controls CLEAN.
- QL4's item 2: H5c and H5d, the reader ALIVE; H5f, the harness's own children DEAD.
- 0 refused rows in `m2/vpr` and `base/vpr` over the 1337 + 376 files the change can reach.
- `NothingLeftBehindTests` 50 OK; `QuantifierReRead3Tests` + `QuantifierReRead2Tests` 17 OK.
- lint-owner-6's claim that a loop prior with the `?` guard is refused: on a real row (item 4).

## Not reproduced

The CLI lint over the two whole directories (lint-owner-6's logs read only: `lint-owner-6/cli-m2_vpr.log` "11336 files clean",
`cli-base_vpr.log` "11073 files clean", both `EXIT=0`; my library runs cover the files the change can reach, not all 22409);
`q3/selftest`; the whole `test_lint_viper.py` (2385), `test_lint_mutate.py`, `test_viper_tokens.py`; the whole `test_run_tests.py`;
`test_viper_mutate.py` (72); `run_tests.py --check-headers`; either agent's mutants; test-mutator-15's patch of `audit-c3`; Silicon on
anything (the lint refuses `qa`, so no run was owed; the control's Silicon verdict is QL4's); an interactive shell with job
control for H5; macOS.

## Disclosure

I wrote nothing in the repository or in A (bytecode off; the tests' `TMPDIR` is `Q5/tmp`). All my files are under `Q5/`:
`gen_q5.py`, `scan_q5.py`, `loop_q5.py` (its finder matched no row: not evidence), `loop2_q5.py`, their logs, `corpus_ql5.log`
(QL3's `corpus_ql3.py`, read only, run from Q5), `nlb-tests.log`, `lint-tests.log`, `p/` (19 probe files with their maps), `h/`
(`stub.py`, `stub2.py`, `h5c.sh`, `h5d.sh`, `h5f.sh`, logs), `tmp/`.
Processes: one corpus run, the scan, the probe scripts, two test runs, `sleep 362` to `367` and the stubs: none left (`ps` read at
02:25:30 UTC: no process with `auditor-ql5` in its arguments, none of my `sleep`s). One `python3 -B scripts/test_run_tests.py`
(pid 1606329, started 02:22:52 UTC) was running then: it is not mine (parent `build/m4.6/s3/test-mutator-16/step1.sh`, cwd
`test-mutator-12/c3root`); I left it alone. A's HEAD is 1847e0e2; nothing under `A/scripts` is newer than my first probe script;
`A/scripts/__pycache__` holds the older files QL3 and QL4 found. `git status` in A still prints "expected submodule path
'third_party/edg' not to be a symbolic link" (the audit worktree's layout; not looked into).
