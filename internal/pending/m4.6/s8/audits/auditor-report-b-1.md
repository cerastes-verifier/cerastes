# auditor-b report 1 (M4.6 session 8, Commit B) -- 2026-12-20T02:34Z

Verdict: PASS WITH SHOULD-FIX. Blocking list: empty.
Audited: refs/tmp/m4.6-s8-bsnap (7a391d19) = $S/audit-b.diff = the working tree's diff of the four src/viper files [R: both diffs byte-equal].
[R] = read in code or in output I produced; [I] = inferred. W = the worktree, S = W/build/m4.6/s8.

## Answers
Q1 (the four widened expectations): each added error is a true failure of that case's wrong program, the first error is unchanged, nothing was removed. [R]
- hc_malloc_read_before_write (st .vpr L74/75/81/82): malloc's view, no write. L74 `.d_schar` (uninitialized, the old L71 +3), L75 `.v_schar == 0` (check; the value is unconstrained even once the flag is assumed), L81/L82 the same for `p[n-1]`. Map rows: uninitialized@t.c:37, check@40, uninitialized@46, check@49, one row each.
- hc_malloc_loop_no_zero (L106/107): old L105 +1 (uninitialized@t.c:37), plus the loop's check@t.c:55.
- hcstr_malloc_no_terminator (L169/180): old `precondition:assertion.false` L168 +1 (application.precondition, out-of-bounds@t.c:87), plus the flag quantifier (uninitialized@t.c:87). Silicon goes on after the failed `str_fz` precondition as if it held (the range row L170 does not fail), and the flags of malloc's cells are still unconstrained: a real fault of the C program (mylen reads indeterminate bytes).
- ro_contract_oob (L91 twice): the `__wf` row is `block == T && 0 <= off && off < 4`; `i` is any int, so `0 <= off` and `off < 4` both fail; the first conjunct holds by loc_inv.
Wrong-reason pass: none found. The harness match is an exact multiset both ways (scripts/run_tests.py:1227-1277: a missing and an extra error both fail), so each widened case is stricter than before: a regression that sets malloc's flags, zeroes malloc's values, drops either bound of the framing row, or drops `str_fz`'s precondition changes the count and fails. Limits of that: issue 4.
Q2 (fail_each_conjunct / Expect::repeat): prints what is meant, no effect elsewhere. [R] `repeat` is the last member (selftest.cpp:55), so no positional initializer shifts; default 1 makes the new loop one push. The frozen binary re-run by me: 4701 lowering, 1323 rejection, 0 problems, exit 0, byte-identical to $S/il-analyst-b/st; against the tip's output exactly 24 files differ (20 .vpr, 4 .vpr.map).
Q3 (the guard): covers all eight keys the harness reads (run_tests.py:321-328) and the near-`verify-options` pattern (:331); wired as a failure: `FAIL (lowering)`, `++bad`, exit 1 (selftest.cpp:1733, main), and check.sh:164-173 also needs the literal `, 0 problems`. [R] Gaps: issues 1 and 2 (no wrong green follows from either).
Q4 (no program changed): yes. [R] All 20 .vpr bodies after the leading comment block are identical to the tip's; the 16 reworded files differ in line 1 only; the 4 maps differ only in the vpr-line column (+3, +1, +1, +1); 2056 `verified` cases before and after.

## Issues
1. SHOULD FIX -- src/viper/selftest.cpp:1704-1729 (`description_problem`): the guard has no test in the tree, and its key list is a hand copy of the harness's. The proof was 12 probe cases in a scratch build ($S/il-analyst-b/guard), not kept. If run_tests.py gains a header key, or the guard is edited wrongly, nothing fails until a full check's Silicon stage. Smallest fix: an in-tree self-check of `description_problem` over the probe strings, counted in `bad`, plus a line in scripts/test_run_tests.py that compares the key list with the harness's `_*_RE` set. The form that removes the class (positive, not a deny-list): a fixed prefix on line 1, so no description can be a header; it changes line 1 of all 4701 .vpr, so it is the orchestrator's decision.
2. NOTE -- same function: narrower character classes than the harness. The harness strips and matches `//\s*<key>:` with Python's Unicode `\s` (form feed, vertical tab, NBSP, ...) and splits with `splitlines()` (also \v \f \x1c-\x1e \x85 U+2028 U+2029); the guard skips only blank and tab and refuses only \r \n. A description that starts with one of those then a key gets past the guard. Outcome in the harness: a header error, an extra expected error, or a skip that `--expect-passed` counts; never a pass. No such character is in any of the 4701 files [R: scan].
3. NOTE -- src/viper/selftest.cpp:123-128 (`fail_each_conjunct`): `times` 0 and 1 are accepted. 0 writes no expectation, and as a case's only expectation it makes the file `expect: verified`. Refuse `times < 2` as a problem. The one caller passes 2.
4. NOTE -- src/viper/selftest_cases69.inc:337-349 (ro_contract_oob): two errors at one line count the failing conjuncts but do not say which. The case kills "one bound dropped" (1 error) and "row holds" (0); it does not kill an off-by-one upper bound (`< 4` to `<= 4`), and no one-sided twin exists beside it (`i >= 0` only, `i < 4` only: one error each). Not introduced by B (the case never passed before); for the mutation lane.
5. NOTE -- cases70.inc:237-246, 260-266, 449-456; cases69.inc:337: the four descriptions (line 1 of the .vpr) still name one error; the reason for the others is only in the .inc comment. Rule 12 says "in its header"; the implementer left two descriptions unchanged on purpose. Orchestrator's call; no effect on any verdict.
6. NOTE (evidence) -- il-analyst-b's report, section 2: its four Silicon runs used `java -jar ... --numberOfErrorsToReport 0`, without the harness's `-Xss128m --numberOfParallelVerifiers 16` (run_tests.py:2813-2819). The results agree with harness-command runs (below), so nothing changes; the report should say so.
7. NOTE -- same report, section 3: "12 throwaway cases" but "4725 lowering cases" (24 more than 4701): the probes were `lcv`, each with a `_vacuity` twin. Consistent; the ten refused probes wrote no .vpr [R: guard/out].

## Reproduced
- audit-b.diff = snapshot diff = working tree diff; only the four files.
- frozen/b (sha256 57ce978e...ffead, = W/build/cerastes-vir-selftest) -> output byte-identical to il-analyst-b/st; frozen/base -> byte-identical to selftest-tip.
- Every one of the 4701 new .vpr parses with the harness's `parse_header` (0 header errors; 2056 verified, 2645 error); the tip's output gives exactly the 18 `twin:` header errors.
- Two direct Silicon runs with the harness's own command (`silicon_command`), under `setsid timeout`, judged by the harness's `parse_silicon_output` + `compare_errors`: ro_contract_oob PASS (91, 91), hcstr_malloc_no_terminator PASS (169, 180). The implementer's four saved outputs judged the same way: PASS for all four.
- selftest-new-run.log: 86 passed, 4 failed, every problem line an "unexpected error"; its lines plus each new header shift equal the new expectations.
- clang-format (pinned, dry run) on the four files: clean. No `"twin: ` literal left in src/viper.

## Not run / not determined
- The exact bytes of the 16 reworded files have not been through Silicon: the orchestrator's run used "(twin) ..." on line 1 (70 of its 90 files are byte-identical to Commit B's, 16 differ in line 1 only, 4 are the widened ones) [R]. PASS is inferred [I]: line 1 is a comment and the headers parse.
- hc_malloc_read_before_write and hc_malloc_loop_no_zero on the new bytes under the harness's command: not run by me (my two runs were spent on the other two). Covered by the implementer's direct runs and the orchestrator's shifted-line harness run.
- run_tests.py, lint_viper.py, check.sh, a rebuild from the snapshot: not run. That frozen/b was built from the snapshot's sources rests on mtimes (sources 02:18:55Z, binary 02:21Z) and on its output matching the diff [I].
- Whether `cerastes verify` shows the ro_contract_oob message twice at one C line for a user: not determined (one `cerastes verify` of the C form would settle it; outside Commit B).
- Why the sessions that added these cases (commits 5d548ed7, b6950935, 2026-12-18) did not see the failures before the nightly: not determined. A HeaderError file is reported in every tier (`reaches_silicon` is false for it, run_tests.py:3182-3186) [I].

## Housekeeping
No file written in the repository; no advisor call. Scratch (outside the repo, because this role may not write in it): /tmp/claude-1000/s/725945654988/scratchpad/audb (hdr.py, sil.py, sil/*.out; the two regenerated output directories were deleted). run_tests.py was imported with `python3 -B` for its parser and matcher only (no runner). No process of mine is left.
