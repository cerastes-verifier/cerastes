[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is test-mutator (instance 13). You change NO file under tests/, doc/, src/ or scripts/ in this
instance: it is one run and its record.

You continue from build/m4.5e2/test-mutator-state.md and build/m4.5e2/test-mutator-report-12.md. The checker
changed once after the session's timed run (430 passed, on the tree e2-j43), and your predecessor changed
thirteen test files afterwards; the session worktree's build is the final joined build (src/ =
refs/tmp/e2-j44; no agent rebuilds there).

Task 14: THE TIMED RUN OF THE SESSION'S NEW AND CHANGED TESTS, AGAIN, ON THE FINAL TREE (the first one was made
on e2-j43; this one is the evidence for the tree that will be committed, and its kept Viper is what the
Viper lint must read):
 1. The file list from `git status --short tests/ doc/modules/ROOT/examples/` (every untracked or modified
    file: 141 new and 4 modified by report 12): say the count; through scripts/run_tests.py with the timing
    wrapper of your state file, 8 jobs, under `flock build/m4.5e2/local-run.lock`, TMPDIR outside the
    worktree (/tmp/claude-1000/s/074123931779/scratchpad), `uptime` before and after.
 2. THE MOMENT THE RUN ENDS, before anything else: copy the harness's kept Viper, build/vpr WITH its MANIFEST,
    to build/m4.5e2/lint/vpr-final/ (`cp -a build/vpr build/m4.5e2/lint/vpr-final`; the directory must not
    exist before: if it does, use vpr-final-2 and say so), and write the run's id and the file count of the
    copy into your report: another harness run overwrites build/vpr, and the lint-owner reads the copy.
 3. Report: passed/failed/skipped and the native-ok counts; EVERY failure with the harness's full message
    (repair NOTHING: report it); every test over 30 s (a test near or over 60 s first) with `uptime`; the
    wall time. Then `python3 scripts/run_tests.py --check-headers`.
Report 13 (build/m4.5e2/test-mutator-report-13.md). No commit. Leave no background job; do not end your turn
while the run is in progress.
