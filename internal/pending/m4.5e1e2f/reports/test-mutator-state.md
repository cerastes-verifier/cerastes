# test-mutator state (Part W)

Done: Task 2 written (six files, see test-mutator-report-1.md). Nothing run.
Files held (new, uncommitted, in the worktree): tests/memory/lint_two_types_main.c, lint_two_types_atoms.c;
tests/memory/negative/lint_two_types_main_check.c, lint_two_types_main_index.c, lint_two_types_atoms_post.c,
lint_two_types_atoms_call.c. Registered rows: report 1's table.
Task 1 (R3 on the frozen build): NOT RUN, waiting for the orchestrator's word that build/e1e2f-frozen/ exists in lane work.
  Command: `. build/m4.5e1e2f/box.env && <box_lane.sh work ...> python3 scripts/rejections.py build/m4.5e1e2f/s0/rejected-base.txt --bin-dir build/e1e2f-frozen -j <work count>`
Timed run of the six files: NOT RUN, waiting for "joined build ready, builds held".
Not started: question 423's Pins: re-pointing (only if told).
Next step: wait for the orchestrator; then Task 1, then the timed run, report 2.
Task 1 DONE (report 2). Next: wait for 'joined build ready, builds held', then timed run of the six files, report 3.
Task 3: 5 of 6 PASS (report 3); atoms_call > 139 s killed, not rerun; waiting.
Task 4 done (report 4): atoms_call withdrawn, one_call PASS 43 s, tm01=63ea0900. Waiting.
Task 5 done (report 5): all four items green.
