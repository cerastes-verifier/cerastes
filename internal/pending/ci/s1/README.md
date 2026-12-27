# The CI side session (2026-12-25), session 1: what is kept here

The session's entry is in `internal/status.md` ("The CI side session"); its plan is `.claude/plans/ci-side-green-ci.md`; its
questions are 1700 to 1716 in `internal/questions.md`. Everything here is evidence and working text of that session, not a
rule: the rules are in records 0011 (item 4), 0016 (items 18 to 21), 0053 (item 4) and 0057 (item 7).

- `orchestrator-state.md`: the state log, times in UTC.
- `briefings/`: what the agents were given (`common.md` first).
- **The audits, all Opus:** `auditor-report-1.md` (H1: Parts A and B), `audit-h2-report.md` (B again, D), `audit-h3-report.md` and
  `audit-h3-report-2.md` (G), `audit-f-report.md`, `audit-f2-report.md`, `audit-f3-report.md`, `audit-f3-report-2.md` (Part F and
  its fixes). `counsel-report-1.md`: the read of record 0011 item 4 (f) before it was filed.
- **The agents' reports:** `harness-a`, `harness-d`, `harness-d2`, `harness-g`, `harness-f` (the harness, `check.sh`, the
  profiles, the fixture list); `workflow-report-1` to `3` (`rerun.yml`); `mutation-report-1.md` (`viper_mutate.py`, with the
  proof's numbers); `tests-report-1` to `3`, `tests-2`, `tests-3`, `tests-4` (the tests of Parts C and F); `edg-backend-report-1`,
  `edg-backend-2`, `-3`, `-4` (Part F's code, with the proofs that no existing Viper, map or refusal output changed).
- `probe-1708.md`: the probe that confirmed question 1708 (a wrong verification, older than the session).
- `slow-tests-alone.txt`: the seven tests that reach 300 s on GitHub's runners, timed alone on the loaded workstation.
- `tools/`: Audit F2's fuzzers (`fuzz.py`, `fuzz_sys.py`, `fuzz_expr.py`), kept for question 1716.
- **The combined full check with S15:** `join-conflicts.md` and `joiner-report-1.md` (the merge `994d35924b` and its two
  conflicted hunks), `static-part-prerun.md` and `boxcheck-report-static.md` (the static part on `cb7bdb8383` before the merge),
  `boxcheck-report-1.md` and `-2.md` (the lane on clang4 and the pre-checks), `boxcheck-run1.md` and `boxcheck-run2.md` (the two
  starts at 48 jobs that were stopped: the long tier was killed for memory in a 120 GB and in a 160 GB container),
  `boxcheck-report-3.md` and `full-check.txt` (the third start, 24 jobs in 160 GB: **the result that counts**, NOT green on 12
  time limits of seven long tests), `long7-workstation.log` (the same seven on the workstation at their own limits: 30 passed),
  `boxcheck-report-4.md` and `scale4-clang4.log` (the same seven on clang4 with every limit times four: 30 passed; the times the
  new limits come from), `boxcheck-report-5.md` and `newlimits-clang4.log` (the seven at the limits of S15's `c6b9265ebf`, no
  time scale: 30 passed, ten runs above half of their limit; the final limits of `fc7a1889f7` were not run),
  `boxcheck-report-6.md` (the cleanup of clang4).
