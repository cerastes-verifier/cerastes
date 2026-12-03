# test-mutator state, M4.5e2 session 2 (instance 1 wrote it, instance 2 updated it at 17:45 UTC; a fresh instance continues from here)

Worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2, branch m4.5e2-s2, base ac8e9027. Lane work = refs/tmp/e2-x20 (e2-il25 + the 8 Part X files).
Every box_lane.sh call: `export TMPDIR=$PWD/build/m4.5e2/tmp; . build/m4.5e2/box.env && scripts/box_lane.sh run work sh -c '...'` (lane work: 6 jobs). I hold lane work's runner.
No commit by me. Reports: build/m4.5e2/test-mutator-report-{1,2,3}.md (1 = Step 0, 2 = registered rows, 3 = Flips X re-run + Part X + doc example).

## Done
- Task 1 (report 1): R3 rc=0 (build/m4.5e2/s0/rejected-base.txt, md5 ad12d1cc...), R1 Flips C 26/26, Flips X lists (build/m4.5e2/s0/flipsx-{expected,borderline}.tsv, flipsx-rerun-{1,2,3}-*.txt).
- Task 2 (report 2): written, never run: Part X (8 files) and Part C item 7 (16 files). Advisor corrections applied (maybe twin uses &p[i]; invariant twins use `m`; bodiless counterparts in the positives).
- Task 3 (report 3, DONE 17:17 UTC): Flips X re-run all 425 files PASS (group 1: 72 files/139 runs; group 2: 265/517; group 3: 88/170; 0 failures), no ordinary test over 120 s (3 tests/long files are), the uniform row stands.
  Alone re-timings stopped on the coordinator's word (only chain3: lane 147 s, frozen 137 s). Part X's new files run once: 7 of 8 PASS; range_struct_past_end_live.c FAILS (two permission errors at L25: the callee's "needs `&p[n]` to point to a live object" and the new row);
  not patched: proposed second `// expect: error permission @ L25` row, awaiting the orchestrator's word. Doc example range_struct_past_end_error.c written, run once (2 PASS), console line in report 3; it is in the worktree only (removed from lane work).
  Lane work left at refs/tmp/e2-x20 (HEAD a06640cd), `git status --short` empty, no process of mine on the box. The six tests/long files all ran in the groups.

## Files I hold (untracked, never shipped but the 8 Part X files, which are in lane work's e2-x20)
- Part X: tests/memory/range_struct_past_end.c; tests/memory/negative/range_struct_past_end_{pass,local,return,live,zero,cell,maybe}.c
- doc example: doc/modules/ROOT/examples/memory/range_struct_past_end_error.c (must-fail, permission at its `ignore(&p[n]);` line, L21)
- Part C item 7, 16 files, NOT run (they wait for Part C's joined build; do not ship them with Part X's snapshot):
  tests/memory/ptr_spec_{result_add,range_result,diff_value,order_statement,invariant_walk,check_add}.c and
  tests/memory/negative/ptr_spec_{result_add_wrong,result_add_caller_wrong,result_add_bound_wrong,range_result_wrong,diff_value_wrong,diff_no_order,order_negation_wrong,invariant_preserved_wrong,invariant_unbounded_wrong,check_add_wrong}.c
  Registered rows (from report 2; `@ L` = the line marked `// <- here`): result_add_wrong postcondition L14; result_add_caller_wrong check L20;
  result_add_bound_wrong out-of-bounds L10 (UNSURE: category, line, second error at the call); range_result_wrong postcondition L13;
  diff_value_wrong postcondition L14; diff_no_order pointer-comparison L10 (UNSURE: line, second error at the call);
  order_negation_wrong check L12; invariant_preserved_wrong invariant-preserved L15; invariant_unbounded_wrong out-of-bounds L15
  (UNSURE: category out-of-bounds vs invariant-entry, back edge too?); check_add_wrong out-of-bounds L12 (UNSURE: category, a second error from the ordering).
  **KNOWN TEST BUG to fix first:** tests/memory/ptr_spec_check_add.c line 13 `(void)a;` of an array is "array `a` used as a value" in C++ mode (edg-backend found it); replace with a use of an element (`(void)a[0];`) or drop it, then re-check the file with check_here.py / native.sh / --check-headers.
- Helpers (read-only or log writers): build/m4.5e2/check_here.py (rows == `<- here` lines), build/m4.5e2/native.sh (clang/gcc cells on this workstation: clang 23, gcc 15; the box's clang-21/gcc-16 decide), build/m4.5e2/s0/{flipsx_scan.py,flipsx_scan2.py,timed_run_tests.py,rungroup.sh}.
  timed_run_tests.py = run_tests.py with per-`cerastes verify` wall times in $TIMES_OUT (the harness has no timing option; one harness at a time per lane: build/vpr.lock refuses a second).

## Waiting for others / open
- The four session-1 staging pins that Part C lifts (reject_contract_pointer_add.c, reject_range_at_offset.c, reject_range_at_element_address.c, ptr_arith_reject_pure_arg.c) are NOT in section 11's Flips C: they wait for the advisor's word; do not delete them on your own. Flips C itself (the files section 11 names) is not applied.
- Part C items 8 to 10 drafts (build/m4.5e2/tests-c-draft/, empty): not written; wait for the orchestrator to say the record's items 8 to 10 are final (S52). The measure question (Part C or D5) is open.
- Part C's first run of its new tests, once timed, on the joined build, after the orchestrator says builds are held.

## Instance 2 (Task 4, steps 1 to 5 DONE, report 4 = build/m4.5e2/test-mutator-report-4.md, handed back 17:45 UTC)
- Message check: 0 existing outputs print the Part X phrase (216 must-fail files, 422 runs, outputs in build/m4.5e2/s0/msg-new/); the 6 quoted doc console blocks are current.
- range_struct_past_end_live.c now has two `permission` rows at L26 (call moved from L25), Pins rewritten. Frozen build: ONE error (the callee's live row), none at the closing brace.
- Three new files in the worktree (untracked): tests/memory/range_struct_pass_matrix_member.c, tests/memory/negative/range_struct_past_end_{cond,owns_callee}.c; ran once in lane work, 16 passed; removed from the lane; lane work at e2-x20, git status empty.
- Worktree tests I hold now: the 8 Part X files + these 3 + the live-file edit; doc example range_struct_past_end_error.c.
- Lane helpers (in lane work build/m4.5e2/s0/ and here): msgcheck_run.sh, probes_run.sh, timed_run_tests.py. Remote background runs survive the `timeout` of a local call: poll for DONE files.
- Report 5 written (build/m4.5e2/test-mutator-report-5.md): A all 13 commands rc=0 (test_lint_viper 1498 OK); B drafts done; Pins lines of range_struct_past_end_{live,owns_callee}.c reworded (no order). NOTHING LEFT for me unless the orchestrator sends more.
- Task 4 continued (coordinator, 17:44 UTC): A = preflight self-tests in lane LINT (e2-x21, c80c7ba120): script build/m4.5e2/s0/preflight.sh, logs in lane lint build/m4.5e2/s0/pf/ (summary.tsv; DONE marker); B = step 6 drafts.
- Step 6 DONE (drafts only, nothing run through the verifier): tests/memory/ptr_spec_check_add.c line 13 is `(void)a[0];`; 42 drafts of record items 8 to 10 under build/m4.5e2/tests-c-draft/{memory,memory/negative}/ with README.md (rows, open questions Q1 to Q7 and the files that depend on each, what is not drafted). Generator build/m4.5e2/gen_c_drafts.py: NEVER RUN AGAIN (the files were edited by hand after it: ptr_spec_apply_offset_nonread.c).
- WHERE THEY LIVE FROM NOW ON (the coordinator's word, to be done by the orchestrator): the 16 ptr_spec_* files of Part C item 7 (tests/memory/ptr_spec_*.c and tests/memory/negative/ptr_spec_*.c) and the 42 drafts are moved out of tests/ into internal/pending/m4.5e2/s2/partC/ for the next session. After that move they are NOT in tests/; the first copy back to tests/ is the next session's Part C run (each file's twin: paths say tests/memory/..., valid once copied back).

## Next exact step for a fresh instance (older text; instance 2's section above is newer)
Read report 3; then (the coordinator's list for a fresh instance) the message-text check of Part X's files, the `_live` file's second row (once the orchestrator agrees), three more Part X files, the Part C drafts; then Part C's tests once timed, Flips C, drafts of items 8 to 10. Before any run, fix ptr_spec_check_add.c (above) and register any new rows in the report.

## FINAL (instance 2 ends here)
- Part X committed (315cbae4). The 16 ptr_spec_* files were removed from tests/ in the worktree (each cmp-identical to its copy first). They and the 42 drafts (+ README) LIVE NOW in internal/pending/m4.5e2/s2/partC/{tests,tests-c-draft}/ (Part C, next session; `twin:` paths say tests/memory/..., valid after copying back). Nothing of mine is left in tests/ untracked except none; no lane work; nothing on the box.
