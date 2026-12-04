[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 11). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, scripts/run_tests.py and its self-test, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/, doc/modules/ROOT/pages/.

You continue from build/m4.5e2/test-mutator-state.md; read it first (the timed run's command: "Task 10"), then
build/m4.5e2/test-mutator-report-10.md and build/m4.5e2/il-analyst-report-17.md (the checker's fixes of audit
round three: X1's refusal at the application's line; V1's refusal of a constants-only offset the checker
cannot compute, with a table of every spelling whose outcome changed, per mode). THE SESSION WORKTREE NOW
HOLDS THE FINAL JOINED BUILD of Part C (src/ = refs/tmp/e2-j43; build/cerastes built from it; no agent is
rebuilding there any more): from now on run the harness IN THE SESSION WORKTREE (TMPDIR outside it:
/tmp/claude-1000/s/074123931779/scratchpad). The harness has no lint step (the Viper lint runs only from
scripts/check.sh), so a lint refusal cannot fail a test of yours.

Task 12, in this order:
 1. Before the timed run, the files that waited for the checker (single-file harness runs, each at most three
    times; corrections of NEW files under question 160, listed):
    - negative/ptr_spec_reject_negative_constants_shifts.c, ..._enumerator.cpp (V1) and
      negative/ptr_spec_reject_apply_unindexed_read.c (X1): they should now be rejected: the tag and the
      line as the tool prints them;
    - NEW (the advisor's rulings 539 and 541; record 0065 items 8 and 10 "As built"):
      (i) `1 + p` as a quantifier's and as an application's pointer argument is ACCEPTED (the encoder builds
      the node of `p + 1`): one positive (a quantifier in a requires with a caller, an application in a
      check) and one twin, in ptr_spec_argument_constant_first.c and its _wrong file;
      (ii) the outcomes V1's rule CHANGED, pinned PER MODE (il-analyst-report-17.md section 3): in a .cpp
      pin: `owns_range(p + (N - 1), n)` with `enum { N = 3 }` is rejected in C++20; in a C-only positive
      (`// mode: c23`) the same program verifies (C folds the enumerator); in a both-modes pin:
      `p + (1 << 1)` rejected, `p + (0u - 1)` rejected, `p + (2147483647 + 1)` rejected (they were an
      accepted form and two error rows before): take tags and lines from the tool;
      (iii) the comment in negative/ptr_spec_reject_argument_variable_offset.c that quotes the checker's
      old wording: bring it to the new text (a comment).
 2. THE ONE TIMED RUN OF THE SESSION'S NEW AND CHANGED TESTS (the plan's budgeted run), by your state file's
    command brought up to date: every untracked or modified file under tests/ and
    doc/modules/ROOT/examples/ (from `git status --short`), through scripts/run_tests.py with the timing
    wrapper, 8 jobs, under `flock build/m4.5e2/local-run.lock` (another agent's proof may hold the lock:
    wait for it; do not run beside it), `uptime` before and after. Report: passed/failed; EVERY failure with
    the harness's full message; every test over 30 s with its time (a test near or over 60 s is named
    first: the plan's rule on slow tests); the total wall time.
 3. ONE correction cycle if the run shows failures that are a NEW test's own fault (a row, a warning, a
    program): repair, list under question 160, and rerun ONLY the files you changed. A failure that is not
    the test's own fault (the tool is wrong, or an existing test changed its outcome) is NOT repaired: it is
    reported FIRST with the output.
 4. After the run: `python3 scripts/run_tests.py --check-headers`; `git status --short tests/
    doc/modules/ROOT/examples/` counted (new / deleted / modified); the final list of the session's
    question-160 corrections (one merged list, reports 1 to 11); the list of the set's files by rule of
    record 0065 items 7 to 10 (which rule each positive and each twin pins), so that the status entry can
    show invariant 2 is met and why the set is over the plan's cap of 44.
Report 11 (build/m4.5e2/test-mutator-report-11.md): item 2's result FIRST; then 1, 3, 4. No commit.
