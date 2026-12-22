# auditor-a4 (M4.6 session 10): re-read scoped to c7's diff, 30 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict (PASS /
PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. **Machine share: 3 verifier runs** (the frozen binaries with
the hook `--cerastes_verify_selftest=silicon_timeout`, or `cerastes verify`; no `run_tests.py`). Time box: **30
minutes**. Another session's java/z3 (an m4.7 worktree) may run on this machine: not yours.

**Scope: only c7's diff against snapshot C** (`$S/edg-backend-667b/c7-vs-snapC.diff`; the build `$S/frozen/c7/`; the
audit worktree `$S/audit-a4` at snapshot `5d1c5e2b` (`refs/tmp/m4.6-s10-snapD`), whose `build/` binaries are c7's; the implementer's report
`$S/edg-backend-667b-report-3.md`). Audit A3 (`$S/auditor-report-a3-1.md`, probes `$S/audits/a3/`) found two items
the session caused, which c7 fixes:
1. **A3's B1:** a macro's replacement text (of the command line or a verified file) that the shared reader cannot
   read is refused (`preprocessor_scan_incomplete`) instead of being read up to the failure, in both channels (the
   `__COUNTER__` channel of record 0074 item 18 and record 0011 item 4's configuration-macro scan).
2. **A3's B2, the gate form:** the paste gate's raw identifier runs also split at every byte from 0x80 (both the
   split and the unsplit runs are looked up).
The other A3 items (B2's direct form, B3, B4, X1, X2) are stated as open in the records by the owner's answer (a) to
question 677: **not your scope**; do not report them again.

**Jobs:** (1) A3's `q06_cmdline_body.c` (with `-D"$(cat p/def_a.txt)"`), `q06k_counter_body.c` (`def_k.txt`), the
`def_e.txt` shape, `inc/i3_times_gate.c` and `i3g`: refused on c7? (2) Does c7's change open any new accepting path
(a macro text the reader cannot read that c7 still reads partly; a raw run split that loses a name; a refusal that
an existing program would now hit: the differential `$S/edg-backend-base-report-7.md`, when it exists, is the
evidence: read, do not redo)? (3) Are the records' sentences on these two items true of the code (decision 0011 item
4's sub-item; decision 0074 item 18's amendment)? Report: verdict, blocking items (program and outcome on c7), what
you did not check. **Say for each item whether this session's changes caused it.**
