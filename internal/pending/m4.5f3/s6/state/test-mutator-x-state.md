# test-mutator-x state
2026-12-15 about 14:25 UTC. Report 1 written (build/m4.5f3/s6/test-mutator-x-report-1.md) and handed back.
## Done
76 new .cpp files under tests/annotations (+negative) and tests/memory (+negative): list in build/m4.5f3/s6/test-mutator-x/files.txt (one-liners: filelist.md and the report). All natively compiled (75; the null-constant pin fails natively by design), annotation expressions type-checked (tc.py), EDG front end clean of numeric errors (P92b wrapper header), line markers and twin graph checked.
No run_tests.py run, no verifier run.
## Next step (after the orchestrator names the frozen build build/m4.5f3/s6/frozen/x<k>/ and gives the runner slot)
1. python3 scripts/run_tests.py --check-headers
2. run the 76 files (mine.sh lists them) with -j 5 on the frozen build; write report 2 with counts, every question-160 correction (reason in the file's header), findings.
3. Re-check pins' tags against edg-backend-x report 2 (provisional ones: by-place pins, user-class pins, member_body, in_code, reject_old, sizeof_array, member line).
## Files changed
Only new files under tests/ (list: files.txt). Scratch: build/m4.5f3/s6/test-mutator-x/ (native.sh, tc.py, chk_lines.py, fixlines.py, twincheck.py, mine.sh, gen_push.py, inc/, inc_tc/, tc/, probes/).
## Processes
None.
