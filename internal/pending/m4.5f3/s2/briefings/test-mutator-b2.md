# test-mutator #2 (a fresh instance), M4.5f3 session 2: Part B's first run, then the rest of the tests

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; **your share: 5 verifier runs**); your predecessor's
briefing `build/m4.5f3/s2/briefings/test-mutator-b.md` (the role, the files, the order of the work), its state file
`build/m4.5f3/s2/test-mutator-state.md` (take it over and keep it), its reports `build/m4.5f3/s2/test-mutator-report-1.md`
and `-2.md` (with the addendum), and the list `build/m4.5f3/s2/test-mutator/part-b-tests.md`. The refusals' tags and
messages are in `build/m4.5f3/s2/edg-backend-report-2.md` (already applied to the drafts). Your reports continue the
numbering: `test-mutator-report-3.md` for this run.

**The frozen build is `b1`** (`build/m4.5f3/s2/frozen/b1/`: `cerastes` sha256 667d7aa9d59b, `cerastes-fe`
8d9536c69f05; the live `build/cerastes` is the same binary: check its sha before and after the run). Nobody builds in
this worktree during your run.

1. **The first run (go now):** one `python3 scripts/run_tests.py -j 5`, timed (`date -u` before and after), with `ps`
   first (no other `run_tests.py`-family runner), over: the 15 Part B files in `tests/` (the 9 whole-function files
   and the 6 item-10 files); F3's four changed programs `tests/memory/pred_loop_pair.c`,
   `tests/memory/negative/pred_loop_pair_alias.c`, `tests/memory/negative/pred_loop_pair_back_edge.c`,
   `tests/memory/negative/pred_loop_back_edge_two_chunks_dropped.c` (their `expect:` lines are NOT to change: a
   changed outcome there is a STOP, report it); and the 21 new self-test cases `build/m4.5f3/s2/b1/selftest/seqb_*.vpr`.
   Classify each mismatch: a test mistake (corrected by hand, the reason in its header (question 160), listed, rerun
   alone once); a tool finding (a refusal or a false alarm of a form the plan's §1 builds, a wrong verdict): report it
   with the file, the expected and actual output, and your reading, never fixed by changing an expectation. **Write
   `test-mutator-report-3.md` and hand back** right after this run (the findings go to the il-analyst or the
   edg-backend the same day).
2. **Then, on my word:** apply the first run's lessons to the 46 drafts, move them into `tests/` with
   `build/m4.5f3/s2/test-mutator/mv_drafts.sh`, `run_tests.py --check-headers`, and the second run over them on the
   build I name.
