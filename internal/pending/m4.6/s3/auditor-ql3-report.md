BLOCKING 2 (both in Part 1, both on the `__wf` framing row of the negated clause, the bound's (b): the ql3 lint is clean and Silicon verifies the lift's own must-fail test; neither is printed by the encoder today. No regression against the base lint found (a). Part 2, the harness: no blocking item; QL2's should-fix 4, 5, 6 are closed on Linux; three new should-fix, two of them regressions of this diff)

# Soundness re-read QL3: the lint after lint-owner-4 and the harness after test-mutator-11 and -12 (ql2 be8d2dd5 to ql3 255b2ca7)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, A = `W/build/m4.6/s3/audit-q` (at `refs/tmp/m4.6-s3-ql3`,
255b2ca7; its `scripts/lint_viper.py` has the sha256 of `W/scripts/lint_viper.py`, bc0327a4...), Q3 = `W/build/m4.6/s3/auditor-ql3`
(all my scratch), Q2 = `W/build/m4.6/s3/auditor-ql2`. Every lint run was the lint as a library, `CERASTES_JOBS=1`,
`PYTHONDONTWRITEBYTECODE=1`, one at a time; Silicon one run at a time with the driver's arguments under `setsid -w timeout`
(`Q3/sil.sh`), 9 runs. Time used: 23:56 to 00:13 UTC of the 35 minutes (from 23:56:17). Marks: [R] read in code or output I produced, [I] inferred.

The probe file of Part 1 is the lift's must-fail test `tests/memory/negative/forall_not_converse_unframed.c` (`expect: error
permission @ L16`), Viper `m2/vpr/tests/memory/negative/forall_not_converse_unframed.c.c23.vpr`: the negated clause at line 49,
its two framing rows at lines 73 and 74 of `pf_anything__0__wf`. Faithful (`Q3/p/c0_faithful_touch.vpr`): lint clean, Silicon 1
error at the row [R].

| question of the briefing | answer |
|---|---|
| (a) a shape the base lint refused that this lint admits | none found [R]: of 100 probe files (mine, QL2's `v/` and `sil/`), the 22 that the base refuses and ql3 admits all hold a negated clause, which the base refuses at the clause ("a user quantifier is a clause of its own", line 49): the lift itself. No file without one (`Q3/diff_base.log`). ql2 to ql3 only adds refusals [R, the diff: four new `return`s, and S7's equality implies the containment it replaces] |
| (a) a row the encoder prints that this lint refuses | none [R]: `q3/selftest` 332, `m2/vpr` 789, `base/vpr` 548 files with a user quantifier or an `hvq_` row, 1669 in all, 0 refused (`Q3/corpus_ql3.log`; as a library: no token check, no MANIFEST message) |
| (b) a shape admitted on the lift's own rows with which a wrong program verifies | yes, two mechanisms: blocking 1 and 2. The clause's own line (guard, antecedent, tail) and the presence of the method and its rows held against my 7 probes [R, `Q3/gen_n.log`] |
| item 2 as scoped (the `hvq_` body shape; the consequent by equality) | holds for QL2's probes [R]: `y1`, `z1`, `w01`, `w02`, `w05` to `w08`, `y3` are refused under ql3 (`Q3/diff_base.log`: of QL2's negated files only the faithful ones, `c01`, `c02`, `c07`, `c13`, and the deferred `w03` and `y2` are clean) |
| the riders of items 1 and 3 | present [R]: `_guard_problem` (`A/scripts/lint_viper.py:13276`), the antecedent's top-level `?` (`:13079`; `c4b`, the `i2` form on the framing row, is refused). The same `?:` one parenthesis in is admitted: blocking 1 (b), should-fix 4 |
| QL2's should-fix 4, 5, 6 (the harness) | 4 closed [R]; 5 closed where `ps` has a session column, not where it has none (as the harness reads macOS) [R, simulated]; 6 closed by the repeated read [R, the code and its tests; QL2's race not rerun] |
| the harness: output lost, a verdict changed | none found for a run that ends [R/I]; a stopped run's last output can be lost through should-fix 6 |
| the harness: the kill reaches a process it did not start | yes, new in this diff: should-fix 6 |

## Blocking (Part 1, the bound's (b))

1. **An unparenthesized `&&` with `?:` is read as conjuncts by the lint and as one `?:` by Viper, in the framing row's prior and in
   its antecedent below the first parenthesis. It is QL2's `w07` and `i2` one parenthesis in: the two new `?` tests look at the
   top level of the line and of the antecedent's content only.** `A/scripts/lint_viper.py:13853` (the line), `:13079`
   (`_top_level_has(ante[1:-1], "?")`), `:13875` and `:13895` (the prior's conjuncts by `_flatten_and_keeping_quantifiers`, each
   only `_heap_free`), `:4442-4453` and `:13829-13843` (the flattening refuses a mix of `&&` with `||` or `==>`, not with `?`),
   `:16057` (S7: the prior only has to end with `&& GUARD)`).
   - (a) the prior, `Q3/p/c1b_prior_lead_ternary.vpr:73-74`: `assert (true ? false : (PRIOR') && (!res)) ==> (forall ...)` (Viper:
     `true ? false : (PRIOR' && (!res))`, a prior that never holds). Lint CLEAN, **Silicon "finished verification
     successfully"**. `c1d_prior_inner_mix_else_false.vpr` (`(PRIOR' ? false : false && (!res))`): CLEAN, **verifies** [R,
     `Q3/gen_c.log`, `gen_d.log`, `p/*.sil.log`]. `c1a` (`? false : true && (!res)`) is CLEAN and fails under Silicon (its else
     branch asks the framing without the `requires`): fail closed by accident; `c1c`, `c1e` CLEAN, not run.
   - (b) the antecedent, `Q3/p/c4a_ante_double_paren_ternary.vpr`: `{ hvq_..._pre(q1) } ((D && path ? false : false)) ==> framing`
     (the `i2` text in one more parenthesis). Lint CLEAN, **Silicon verifies**. `c4c_ante_mix_one_level_down.vpr`:
     `((D && path ? false : false) && true) ==> framing` (not a double parenthesis): CLEAN, **verifies** [R, `gen_d.log`,
     `gen_e.log`]. So "the antecedent's content is not again one parenthesis" would not close it; the mix can sit at any `&&`
     level that `carries_type_range` flattens.
   - Against the base: the base lint refuses each of these files at the negated clause (`Q3/diff_base.log`), so no program
     with them was admitted before the lift. The base's `wf_assert_verdict` passes the same row text (`gen_c.log`, the `base=`
     column): the hole in the row rule is older, the exposure is the lift's. If the bound's last sentence is meant to cover
     that, this item is should-fix; I read (b) as written.
   - Cost [R, `Q3/measure.py`, `measure.log`]: in the three corpora no `&&` level (after unwrapping, at any depth) of a prior or
     of an antecedent's content has a `?` outside every parenthesis: 0 of 12995 lines with a prior or guard, 0 of 70173
     quantifier bodies; no antecedent is in two parentheses (0 of 70173). So the one condition "where `&&` splits a text, the
     text has no `?` outside every parenthesis" (the `ValueError` the two flattenings already raise for `||` and `==>`)
     refuses nothing there and closes (a), (b), should-fix 4 and lint-owner-4's own note on `loop_prior_verdict`. The
     flattenings have other callers (not measured): the corpus run decides, or the condition goes into
     `wf_assert_verdict`, `carries_type_range` and `loop_prior_verdict` alone.

2. **A place of the framing consequent is not tied to anything: the count of another range atom passes the equality.**
   `A/scripts/lint_viper.py:15976-16000` (`pf_framing_ok`: `Y` any name, `CNT` any printed expression without the binder),
   `:16059`. Lint-owner-4 lists it ("what equality cannot see"); here it is shown to meet (b).
   - `Q3/p/c3d_count_of_other_atom.vpr:74`: the place of `b` reads `(offset_of(p_b__1) + p_n__3)` where the lowering prints
     `p_m__4` (the test's `requires` is `m < n`, `b` held for `m` elements). Lint CLEAN, **Silicon verifies** [R]. (`c3a`, a
     literal count 99999999999, is CLEAN and fails: not every wrong count is weaker.)
   - It is a content form, as `&& false` is; unlike it, a tie is cheap and refuses nothing [R, `measure.log`]: in the corpora
     every place of every `hvq_pf_..._pre` row whose consequent is the place grammar (2003 places in 1103 rows; 74 more rows
     are not framing rows of that grammar) has `((offset_of(Y) + CNT) <= len(block_of(Y)))` as a text of its own row's prior:
     2003 of 2003. The stronger anchor is the function's own line `requires forall k: Int :: { loc(block_of(Y), k) } ((offset_of(Y)
     <= k) && (k < (offset_of(Y) + CNT))) ==> acc(loc(block_of(Y), k).v_T, wildcard)` (lines 41 and 47 of the probe file): not
     measured. If the orchestrator holds the count to be out of a shape lint's reach, this is should-fix with that cost.

## Should fix (Part 1)

3. **The `&& false` form on the framing row itself verifies the must-fail test** (deferred by the orchestrator's scope, so not
   counted): `Q3/p/c2b_ante_and_false.vpr`, `((D && path) && false) ==> framing`: lint CLEAN, Silicon verifies [R]. QL2 had run
   only the loop form (`i1`). Cost: lint-owner-4's (the path walk re-derived); nothing cheaper found.
4. **Blocking 1's mechanism on the rows the base also admits** (loop `assert` and `invariant` rows, the prior of
   `loop_prior_verdict`): the code is the same (`quantifier_body_shape_problem`, the flattenings), so `((D && path ? false :
   false)) ==> E` passes there too [I: not run on a loop row; `c4a` is the same function on a `__wf` row]. Closed by blocking
   1's condition at no further cost.

## Should fix (Part 2, the harness)

5. **Regression against ql2 and the base: every kill now depends on `ps`; where the table cannot be read nothing is killed,
   not even the tool at its timeout, and the harness then waits for it without a bound** (the base's `subprocess.run(...,
   timeout=)` killed the tool, `31ca9b27:scripts/run_tests.py:2503`). `A/scripts/run_tests.py:2565-2578`
   (the victims come from the table alone; `root` is added only if the table lists it, `:2566`), `:2518`, `:2520`, `:2530`
   (`process_table` returns `[]` when `ps` is missing, fails, or takes more than 30 s: a machine out of memory or of
   processes is where the kill matters), `:2658-2659` (`kill_process_tree(proc.pid)`, then `proc.wait()` with no timeout).
   With `process_table` returning `[]` (`Q3/h/exp.py`, `exp.log`) [R]: H2, a 1 s timeout on `sleep 6`: ql2 raises after 1.0
   s, ql3 after 6.0 s (the tool was never killed; a tool that hangs would hang the run); H3, after a normal exit the tool's
   child in its own group: ql2 dead (the group kill needed no table), ql3 alive. No verdict changes (`TimeoutExpired` is
   still raised). No test has an unreadable table for `kill_process_tree` [R, grep: the mocked tables of
   `test_run_tests.py:645-668` are never empty for a live root]. An unreaped child's pid cannot be reused: `root` and its
   group can be killed first without the table when `reaped` is false, and the group with `reaped` true as ql2 did.
6. **New in this diff: a stop kills, by pid, every process of the harness's own process group when the harness leads it.**
   `:2565` (`pgid == root`) with `:2621` (`kill_process_tree(os.getpid())`); `kill_process_group` keeps its "never the caller's
   own group" (`:2536`), the by-pid loop at `:2580` does not. A pipeline of a job-control shell (`python3 scripts/run_tests.py
   ... | tee log`) puts `tee` in the group the harness leads. H1 (`exp.log`): a `sleep` put in the stub's group by another
   parent, SIGTERM to the stub alone: ql2 leaves it, **ql3 kills it** [R]; the same with a real pipeline under `set -m`
   (`Q3/h/pipe.sh`, `pipe.log`: `stub.py | sleep 335`, the `sleep` a child of the shell in the stub's group: ALIVE with ql2,
   "Killed" with ql3) [R]. The stopped run's last flush (`:2622-2626`) then goes
   to a dead reader. Not reached under a non-interactive `bash -c`, GNU `timeout` or `setsid` (the harness leads no group
   that others share) [I]. Fix: for `root == os.getpid()` take no victim by `pgid`.
7. **Should-fix 5 of QL2 is closed only where `ps` has `sid`.** H4 (`Q3/h/exp2.py`, `exp2.log`): a tool that exits normally and
   leaves a child in a group of its own: dead with the session column; with the column masked (what `process_table` gives
   on macOS, `:2509`) alive [R; macOS itself not run]. The orphan is in no group or tree of the root. Not determined: whether
   macOS's `ps` has a usable session keyword (`sess`); one run of `ps -A -o pid=,sess=` on the CI image settles it.

## Notes

8. The clause's own line and the method [R, `Q3/gen_n.log`]: refused: the antecedent in two parentheses (`n1`), a `?:` in the
   antecedent (`n2`), the guard in two parentheses (`n3`), the guard `(!true)` (`n7`, by S7's guard match only, as QL2's note
   9), the `__wf` method removed or renamed (`n4`, `n6`), the two rows removed (`n5`). Equality refused `(false ==> framing)`
   and a consequent in one more parenthesis (`c3b`, `c3c`); `c2a` and `c2c` (an antecedent without the type's range) refused.
9. `UserQuantifierTests`' fixture lost its bare guard `v_n != 0` (lint-owner-4's flag): the corpora hold no positive
   quantifier line under a guard that is an atom, bare or in a parenthesis (grep over `m2/vpr` and `q3/selftest`: 0). Not
   determined: whether the printer can write an atom guard and how; if it writes it bare the lint refuses a valid program
   (fail closed). A test whose clause guard is one `bool` formal settles it.
10. The harness: one `ps` per tool run after a normal exit, two when something was left; the pid-reuse windows of QL2's note
    11 remain, narrower for the tool itself (`reaped`), and a snapshot is now read up to 10 times [I]. Should-fix 4 [R]:
    `install_stop_handlers()` in the three `__main__` blocks (`mutate.py:2133`, `regen_vpr.py:179`, `rejections.py:431`), and
    the rule test over `scripts/*.py`.

## Reproduced

- The corpus as a library with ql3: 1669 files, 0 refused (`Q3/corpus_ql3.py`, `.log`; 184 s).
- `test_lint_viper.py QuantifierReRead2Tests UserQuantifierTests QuantifierReReadTests NegatedQuantifierTests` in A: 44 tests OK
  (`Q3/lint-tests.log`); `test_run_tests.py NothingLeftBehindTests` in A: 32 tests OK, 31.6 s (`Q3/nlb-tests.log`); no `sleep`
  of theirs left.
- QL2's probes under ql3 and under the base (`Q3/diff_base.py`, the base lint in a scratch tree whose `internal` is W's): base
  refused and ql3 refused 62, base refused and ql3 clean 22 (all with a negated clause), base clean and ql3 refused 11, both
  clean 5 (none with a negated clause).
- lint-owner-4's counts by my own script: no antecedent outside one parenthesis (0 of 70173), the place grammar in the
  `hvq_pf_` rows.

## Not reproduced

The CLI lint over the three directories (18 minutes; the token check and MANIFEST messages are not in the library run); the
whole `test_lint_viper.py` (2376), `test_lint_mutate.py`, `test_viper_tokens.py`; lint-owner-4's 16 mutants; the whole
`test_run_tests.py`, `test_viper_mutate.py`; QL2's race (`race2.py`) against ql3; the mutators' weakenings by hand; a real
`mutate.py`, `regen_vpr.py` or `rejections.py` run stopped by a signal; anything on macOS; the `c++20` twin of the probe file.

## Disclosure

I wrote nothing in the repository or in A (bytecode writing off; `A/scripts/__pycache__` is of 18:49 UTC, before my run; A's
HEAD is 255b2ca7). All files of mine are under `Q3/`: `corpus_ql3.py`, `gen_c.py`, `gen_d.py`, `gen_e.py`, `gen_n.py`,
`base_n0.py`, `diff_base.py`, `measure.py`, `sil.sh`, their `.log` files, `p/` (probe files and Silicon logs), `base/` and
`basetree/` (the base lint, `git show 31ca9b27:scripts/lint_viper.py`; `basetree/internal` is a symbolic link to `W/internal`),
`h/` (`exp.py`, `exp2.py`, `pipe.sh`, `stub.py`, `tool4.py`, ql2's `run_tests.py` under `h/ql2`, logs, pid files), `tmp/` (the tests'
`TMPDIR`). `base_n0.log` is from the base lint outside a tree (its messages on the decisions' files are the copy's, not the
base's): `diff_base.log` replaces it. Processes: 9 Silicon runs, the corpus run, the two test runs, the `sleep 331` to `335`
and `sleep 6` of the harness experiments: all ended or killed by pid; `ps` shows none of mine. A Silicon with
`--numberOfParallelVerifiers 16 program.vpr` was running during my run: not mine, not touched.
