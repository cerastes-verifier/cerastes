# auditor-b (M4.6 session 8): Commit B, the VIR self-test cases the Linux nightly refused (scoped read, 20 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s8`).
You cannot write files: hand back the report (or the path of a scratch file holding it), the verdict (PASS / PASS WITH
SHOULD-FIX / BLOCKING) and the blocking list; the orchestrator saves it as `$S/auditor-report-b-1.md`. No verifier run
is needed; if you probe, at most 2 direct Silicon runs under `setsid timeout`, no `run_tests.py`.

**What changed and why.** `check.sh` runs `run_tests.py` over the VIR self-test's `.vpr` files; the nightly 50490091122
failed on every Linux test slice there. 18 cases had a description starting `twin: ` (the description is the `.vpr`'s
first line, which the harness read as a header and refused: they had never run in Silicon); 4 cases expected fewer
errors than Silicon reports. The diff: `$S/audit-b.diff` (snapshot `refs/tmp/m4.6-s8-bsnap` = `7a391d19`, on the tip
`07708f61`; `src/viper/selftest.cpp` and `selftest_cases69/70/72.inc`). The implementer's report:
`$S/il-analyst-b-report-1.md`. The orchestrator's Silicon run of the tip's cases with line 1 reworded:
`$S/selftest-new-run.log` (86 of 90 passed; the 4 failures were only extra errors); the regenerated output of the
change: `$S/il-analyst-b/st/` (the 20 changed `.vpr` files against `$S/selftest-tip/`).

**Questions:**
1. Is each widened expectation a true failure of that case's wrong program (`hc_malloc_read_before_write`,
   `hc_malloc_loop_no_zero`, `hcstr_malloc_no_terminator`, `ro_contract_oob`), and does each case still pin the error it
   was written for (the first error unchanged, nothing removed)? Could the widening hide a case that now passes for
   the wrong reason?
2. Do the new `Kit::fail_each_conjunct` and `Expect::repeat` print exactly the expectations meant (the harness matches
   the multiset of category and line), with no effect on any other case (the diff of the whole output is only these 20
   files)?
3. Does the guard (`description_problem`) cover every header key the harness reads (`scripts/run_tests.py` about lines
   319 to 327) and is it wired so the self-test fails (a problem count, a nonzero exit) rather than warns?
4. No case's program changed (the 16 reworded files differ in line 1 only)?
