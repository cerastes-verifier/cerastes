[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is test-mutator (instance 15). You change ONE file of this session and rerun it.

You continue from build/m4.5e2/test-mutator-state.md and build/m4.5e2/test-mutator-report-14.md.

Task 16: tests/memory/ptr_spec_apply_quantified_callee_row.c (new this session; question 160) holds a function
that applies the quantified callee `mu` IN A LOOP INVARIANT over a local array. The Viper lint's
application-guard rule (an OLDER rule: the frozen base lint refuses the same lines; the full check lints
every test's Viper) refuses that form whatever this session's patches do; the form is the base's, not Part
C's, and its lint gap goes to S9's list. REMOVE THAT ONE FUNCTION (the loop-invariant one) from the file,
keeping the two `check` applications (`m[1]` and `m[0]`) and every registered row's meaning (the file is
`verified`; say whether any line number in a comment or header moved); bring its `Pins:` line to say that the
invariant position is not pinned here and why. The twin negative/ptr_spec_apply_quantified_callee_row_wrong.c
is unchanged unless it holds an invariant too (say).
Then rerun, through the harness in the session worktree (TMPDIR outside it:
/tmp/claude-1000/s/074123931779/scratchpad; single files need no lock): the positive and its twin, both modes;
copy the positive's kept Viper (build/vpr, the files of that run) to build/m4.5e2/lint/vpr-final-4-row/ the
moment the run ends; `python3 scripts/run_tests.py --check-headers`; native.sh over the positive;
`git status --short tests/ doc/modules/ROOT/examples/` counted.
Report 15 (build/m4.5e2/test-mutator-report-15.md): the function removed (quote it); the rerun's result; the
copy's file list. No commit; change nothing else; no background job left.
