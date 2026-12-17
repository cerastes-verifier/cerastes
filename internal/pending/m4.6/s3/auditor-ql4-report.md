BLOCKING 2 (one in the lint, a variant of QL3's blocking 1 one operator over; one in the harness under (d), older than this diff. QL3's own probes are all closed; no refused corpus row; no base regression found)

# Soundness re-read QL4: the lint after lint-owner-5 and the harness after test-mutator-14 (ql3 255b2ca7 to ql4 ee015f73)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, A = `W/build/m4.6/s3/audit-q` (HEAD ee015f73 =
`refs/tmp/m4.6-s3-ql4`; its `lint_viper.py`, `run_tests.py`, `viper_mutate.py` have the sha256 of W's: fdaa81c5..., 347be972...,
c014415f...), Q4 = `W/build/m4.6/s3/auditor-ql4` (all my scratch), Q3 = `W/build/m4.6/s3/auditor-ql3`. Every lint run was the lint
as a library, `CERASTES_JOBS=1`, bytecode off; Silicon 2 runs, one at a time, `setsid -w timeout` (`Q4/sil.sh`). Time: 01:21:35 to
01:35 UTC of the 20 minutes. Marks: [R] read in code or output I produced, [I] inferred. The advisor was not called.

| bound | answer |
|---|---|
| (a) QL3 blocking 1 (`?` at any `&&` level of a prior or an antecedent) | QL3's probes closed [R]: `c1a` to `c1e`, `c4a`, `c4b`, `c4c` REFUSED; my `&&`-level variants (`qc`, `qc2`, `qc3`, `qd1` to `qd5`) REFUSED. **Not closed one operator over: blocking 1 below** (`qa`, `qf2`: the `?:` at the `==>` of a guarded quantifier of the prior) |
| (a) QL3 blocking 2 (a place tied to its own row's prior) | closed [R]: `c3d` REFUSED (also `c3a`, `c3b`, `c3c`); variants `qe2` (count spaced), `qe3` (a sum), `qe4` (both rows), `qe5` (the bound only under a guard of a prior quantifier) REFUSED. `qe1` (the count of the other atom AND its bound added to the prior) is CLEAN: that is the deferred item (the places against the function's `requires`), not reported |
| (b) a row the encoder prints refused | none [R]: `q3/selftest` 332, `m2/vpr` 789, `base/vpr` 548 files with a user quantifier or an `hvq_` row, 1669, 0 refused (`Q4/corpus_ql4.log`, 183 s; library run: no token check, no MANIFEST message) |
| (c) a regression against the base lint | none found [R]: of 121 probe files (QL3's 44, QL2's `v/` and `sil/`, my 21) the 20 that the base refuses and ql4 admits all hold a negated clause (the lift; `Q4/gen_q4.log`). The diff adds refusals only, except through six fallbacks: should-fix 3, not determined |
| (d) a failing test passes | none found [R, the diff]: both new bounded waits are followed by the `raise` of the original exception (`A/scripts/run_tests.py:2716-2717`, `A/scripts/viper_mutate.py:487-488`) |
| (d) a kill reaches a process the harness did not start | QL3's should-fix 6 (the pipeline) closed [R, H1]. **Yes in another topology: blocking 2 below** (H5c) |
| QL3 harness should-fix 5 (kills depend on `ps`; unbounded wait) | closed [R]: with `process_table` returning `[]`, a 1 s timeout on `sleep 348` raises after 1.0 s and the tool is dead (H2); a child left in the tool's group after a normal exit is dead (H3) (`Q4/h/exp.py`, `h.log`) |
| QL3 harness should-fix 7 (`ps` without `sid`) | code read only [R, the diff: `session_of`, `os.getsid`]; its tests are in `NothingLeftBehindTests` (result below); macOS not run (deferred, not reported) |

## Blocking

1. **(a), the lint: an unparenthesized `?:` in the GUARD of a quantifier conjunct of the framing row's prior is read by the lint as
   `G ==> (forall ...)` and by Viper as one `?:`. It is QL3's blocking 1 at the `==>` of `split_guard` instead of at an `&&`, and
   QL2's blocking 1 (`_guard_problem`, `A/scripts/lint_viper.py:13272-13282`, the clause's guard is one parenthesis) never applied to
   the rows of `f__wf`.** `A/scripts/lint_viper.py:13838` (`_flatten_and_keeping_quantifiers` returns a conjunct that holds a `forall`
   and has a `split_guard` whole, BEFORE the new `?` test at `:13846-13847`), `:13888-13897` (`guarded`: the guard is only
   `_plain_condition_problem`, heap-free), `:11201-11215` (`split_guard`: the guard is the text before the first top-level `==>`).
   - `Q4/p/qa_prior_quant_guard_ternary.vpr:73-74` (the lift's must-fail test `tests/memory/negative/forall_not_converse_unframed.c`,
     c23; both framing rows): `assert (((true ? false : true ==> (forall q0: Int :: { hvq_..._pre(q0) } (D) ==> framing)) && PRIOR') &&
     (!res)) ==> (forall ...)`. Viper: `true ? false : (true ==> forall ...)`, a conjunct that never holds, so the row asks nothing.
     ql4 lint CLEAN; **Silicon "finished verification successfully in 3.16s"**; the faithful control `q0_faithful_touch.vpr`: lint
     CLEAN, Silicon 1 error at the row [R, `Q4/gen_q4.log`, `Q4/p/*.sil.log`]. `qf2` (`true && true ? false : true ==> (forall ...)`):
     CLEAN, not run under Silicon [R]. `qa2` (`false <==> true ==> ...`) and the same text as the row's conclusion (`qf1`) are
     REFUSED [R].
   - Against the base: the base refuses the file at the negated clause (as every file of the lift): no program was admitted
     before the lift; the encoder prints no such row.
   - What I cannot decide for you: the same must-fail test also verifies with a plain false conjunct in the prior, which is the
     deferred content class and stays admitted (`qb_prior_false_conjunct.vpr`, `((1 == 2) && PRIOR')`, and `qf3`, the `?:` in a
     parenthesis: both CLEAN [R], not run under Silicon [I: a false prior]). So this item is the regrouping mechanism, not new
     reach. I count it under (a) as written ("a variant of the same mechanism"); if "the same mechanism" means `&&` levels
     only, it is should-fix.
   - Cost [R, `Q4/measure_guard.py`, `measure_guard.log`]: in the three corpora (1669 files, the lint run with `split_guard` wrapped; 0 refused again) `split_guard` returned 16544 guarded quantifiers and none has a `?` outside every parenthesis of its guard: the refusal costs nothing there. The fix is the clause rule on the rows: in `guarded` (or in
     `split_guard`) a guard with a `?` outside every parenthesis is refused (stricter: the guard is one parenthesis, as
     `_guard_problem`; that form not measured). One test on the framing row's prior, one on a loop row.

2. **(d), the harness: a stop (SIGTERM, SIGINT, SIGHUP) kills, by pid, a child that the harness's pid already had when Python
   started: the reader of a bash process substitution, `python3 scripts/run_tests.py ... > >(tee log)`.** bash forks the command's
   process, that process starts the substitution and then becomes `python3`, so `tee` is a child of the harness that the harness did
   not start. `A/scripts/run_tests.py:2589-2590` (`if own: victims.update(children.get(root, ()))`: every child of the caller),
   `:2613` (killed by pid), `:2677` (`kill_process_tree(os.getpid())`).
   - H5c (`Q4/h/psub3.sh`, `h5c.log`): `python3 stub.py > >(sleep 352) &` in a bash script; the reader's parent is the `python3`
     pid (`ps`: reader 1592040, ppid 1592038 = the stub); SIGTERM to the stub alone: **the reader is DEAD**. H5d (the same line
     under `bash -c '...'`): DEAD. Control H5e (`psub5.sh`): SIGKILL to the stub (no handler runs): the reader is ALIVE, so the
     handler is what kills it [R]. The stopped run's last output then goes to a dead reader, as in QL3's should-fix 6.
   - Older than this diff [I, read not run]: ql3 put `root` and then its children among the victims through the table too; the
     base has no stop handler (the reader lived). The diff's own new docstring claim (`:2576`, `:2669`: "never ... the
     harness at the head of a `set -m` pipeline does not own `tee`") holds for the pipeline (H1) and not for this form.
   - Cost [I]: `install_stop_handlers()` runs before any tool starts: read the table there once and keep the children the
     process already has; in the `own` branch leave them (and what descends from them only) out. An un-reaped foreign child
     keeps its pid until the harness exits, so the set cannot go stale. About 10 lines and one test (a stub with a pre-exec
     child, the twin without the set). Or: kill only what `start_tracked` started and its descendants.

## Should fix

3. **(c) not determined: six callers turn the new `ValueError` into "the whole text is one part" instead of a refusal**, so for a
   text that mixes `&&` with `?:` outside a parenthesis they now read something else than ql3 and the base did:
   `A/scripts/lint_viper.py:13558` (the atoms of a clause: a guarded atom `(g ==> acc(...))` of such a clause is now recorded
   without its guard [I]), `:15607` and `:15656` (`_memory_free_conjuncts`, the `requires` of a `pf_` function: a mixed clause that
   is not heap-free as a whole now gives no conjunct [I]), `:16255`, `:16356`, `:18441` (these three compare the whole text or
   apply the same tests to it: stricter or equal [I]). Viper reads such a clause as one `?:`, so one part is the truer reading,
   but fewer recorded guards or conjuncts can be a weaker rule. No probe of mine reaches them (all 121 are row edits), and the
   corpora have no such text (0 refused). What settles it: one file with `requires c ? acc(X.v_T, p) : true && (g ==> acc(Y.v_T,
   p))` on a method with an `f__wf`, and one with a mixed `requires` on a `pf_` function, base against ql4. Cost of closing it
   without the probe: those callers report a problem at the clause on this `ValueError` (the corpora decide, as for the two
   flattenings).
4. **The unconditional group kill after a normal exit comes after the table read** (`A/scripts/run_tests.py:2605-2606`, with
   `reaped=True` from `:2718`): when nothing of the tool is left its pgid is free for up to one `ps` (at most `PS_TIMEOUT_S`) before
   `killpg(root)`. It is QL2's note 11 (pid reuse), a little wider than ql2's immediate group kill [I]. Cost: for `reaped`, kill
   the group before the read (the docstring's reason for reading first, reparenting, is about a root that is still alive).

## Notes

5. The two orders that lint-owner-5 changed (the shape rule before the type range in `quantifier_problem` and in
   `wf_assert_verdict`'s `quantifier`) refuse the same set [R, the diff: a row is refused iff either rule gives a reason, before
   and after]; only the message changes (`qd1`: the shape message; `qd2`, `qd3`: the range message).
6. `pf_framing_ok`'s tie is by squashed text to a `&&` leaf of the same row's raw prior; `Y` by back-reference, the count by
   `(.+)` under `_printed_expression_ok` [R, `:16002-16009`]. A bound under a guard, in a `?:` or in another row is not a leaf
   (`qe5`; lint-owner-5's unit cases not rerun one by one).
7. `_split_top`, `_top_level_has` and `_group_end` count `(` and `)` only [R, `:4424`, `:13058`]: a `?` inside `[...]` counts as top
   level (refused: fail closed; `qd5` is refused earlier, at the `[`).

## Reproduced

- QL3's probes under ql4 and the base, and 21 new ones (`Q4/gen_q4.py`, `gen_q4.log`); the corpus as a library, 1669 files, 0
  refused (`Q4/corpus_ql4.log`); Silicon on `qa` (verifies) and `q0` (1 error).
- The harness: H1 (QL3's pipeline: the other member ALIVE now), H2, H3 (the table unreadable), H5c, H5d, H5e (`Q4/h/*.log`).
- In A: `test_run_tests.py NothingLeftBehindTests`, 47 tests OK, 72.9 s (`Q4/nlb-tests.log`; 15 of them new in this diff, by name); `test_lint_viper.py QuantifierReRead3Tests QuantifierReRead2Tests`, 14 tests OK, 17.1 s (`Q4/lint-tests.log`).

## Not reproduced

The CLI lint over the three directories; the whole `test_lint_viper.py` (2382), `test_lint_mutate.py`, `test_viper_tokens.py`;
lint-owner-5's 7 mutants; the whole `test_run_tests.py` and `test_viper_mutate.py`; test-mutator-14's report was not read line by
line against its tests (only the diff of `run_tests.py` and `viper_mutate.py` and the new tests' names); a hanging `ps` (its
test's name read only); H5 on ql3 or ql2; anything on macOS; Silicon on `qf2`, `qb`, `qe1`; the `c++20` twin of the probe file.

## Disclosure

I wrote nothing in the repository or in A (bytecode off; the tests' `TMPDIR` is `Q4/tmp`). All files of mine are under `Q4/`:
`gen_q4.py`, `measure_guard.py`, `sil.sh`, their logs, `corpus_ql4.log` (QL3's `corpus_ql3.py`, read only, run from Q4), `p/` (probe
files and two Silicon logs), `h/` (`stub.py`, `pipe.sh`, `psub.sh` to `psub5.sh`, `exp.py`, logs), `tmp/`. Two of my first harness
probes were wrong and are not evidence: `psub.sh` (H5) and `psub2.sh` (H5b) sent the signal to the wrong pid (`pgrep` matched the
`bash -c` wrapper, then a stub left by H5); the stub they left was killed by pid before H5c. Processes: 2 Silicon runs, 2 corpus
runs, the test runs, `sleep 346` to `354` and the stubs: none left (`ps` read at 01:33:43 UTC: no process with `auditor-ql4`, `silicon` or `z3` in its arguments, none of my `sleep`s).
`A/scripts/__pycache__` holds files of 17:53 to 18:49 UTC only (before my run, as QL3 found them); A's HEAD is ee015f73. `git status` in A prints "expected submodule path 'third_party/edg' not to be a symbolic link" (the audit worktree's layout; not looked into).
