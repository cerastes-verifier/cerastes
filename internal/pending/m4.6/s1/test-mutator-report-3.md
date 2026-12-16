# test-mutator, M4.6 session 1, report 3: one more Commit R line

Done [R]: `tests/memory/negative/own_payload_reject_string.c` line 5: `Pre-registered from record 0073 "Not built" (M4.6)` ->
`Pre-registered from record 0073 "Not built" (M4.6 then; home M8 since M4.6's Commit R)`. One substring, one line, no line
added or removed. Line 4 is as report 2 left it (the two allocation-rule mentions keep M4.6). No `expect:`, `mode:` or `twin:`
line touched (the diff of the file has none), no other file touched. The file's diff is now 2/2 (lines 4 and 5).

`git diff --stat -- tests`: 21 files changed, 22 insertions, 22 deletions (every other file still 1/1).

`python3 scripts/run_tests.py --check-headers`, run once: **9385 of 9385 headers ok, 0 orphan golden files, 1 skipped**
(`tests/differential/verifast`, as before). No other run, no process left, Part A not started.
