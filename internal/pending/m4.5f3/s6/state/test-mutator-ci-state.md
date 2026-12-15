# test-mutator-ci state
- started 2026-12-15 12:48 UTC. Waiting for build/m4.5f3/s6/base/BASELINE-DONE.
- Next: probe under build/m4.5f3/s6/test-mutator-ci/, then edit tests/annotations/negative/lemma_reject_call_malloc.c line 14 + header, one run_tests run.
- Files changed: none yet. Processes: none.
- edit applied (line 6 note + L14); next: one run_tests run
- DONE, report 1 written
## Task 3 (q1w): written, not run
- edited tests/annotations/negative/lemma_ensures_at_end.c (L13); new negative/lemma_seq_row_line_{requires,check,local}.c, positive twins tests/annotations/lemma_seq_row_line_{requires,check,local}_ok.c
- next: wait build/m4.5f3/s6/frozen/q1w/SHA256, run the 7 files with that binary, --check-headers, report-3
- task 3 DONE, report-3 written
## Task 4 (q1x): writing 7 negative + 7 twin tests lemma_seq_row_line_{take,callarg,clausefallback,bodylimit,bodylen,macrooperand,ordmulti}[_ok].c; build == frozen/q1x checked 12:xx
- task 4 DONE, report-4 written
- task 6 written, not yet run: waiting frozen/x6 + orchestrator word; then run 4 files via run_tests.py, check build==x6 sha, --check-headers, update report-6
- task 6/7 DONE: 4 files pass on x6; report-7 written
- task 8 DONE report-8
## Task 9 mutation lane: set in build/m4.5f3/s6/mut/set.txt (74), regen -> build/m4.5f3/s6/mut/vpr, then viper_mutate -j 6 > build/m4.5f3/s6/mut/run.log; check ps before restarting
- task 9 lane done; report-9 written (83 NEW unkilled groups, awaiting orchestrator decision)
- task 10 DONE: 5 twins, mut2 lane, report-10
