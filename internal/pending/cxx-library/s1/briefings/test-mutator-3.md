# test-mutator, briefing 3 (a third, fresh instance): the tests of question 2129 under the new rule; then part P's last run

Read: S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/test-mutator-report-2.md and -3.md (your predecessor's: what is written, where, and what is owed);
record 0011's last section and record 0083 item 4 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/; S/edg-backend-A-report-4.md, "For test-mutator".
**You own:** tests/, scripts/test_run_tests.py, scripts/shim_fingerprint.py, test_shim_fingerprint.py, run_selftests.py, test_check_parts.py, check.sh (the one line).

**Job 1 (now):** the class UserHeaderPassedByTests in scripts/test_run_tests.py was written for a rule that is withdrawn (uncommitted; you may rewrite it freely). Make it test the
rule of question 2140: the driver compares the tokens with the user's -I directories last and first. The builder's list of messages, positions, must-fail and accepted cases is in his report.
Keep every wrong program (Q1's F1, F2, F3, F5, F9, F10; two shims; include/ first; irow.cpp) with its real content, each with a twin that is accepted; no FIFO case that waits 300 s.
Cases that depend on the vlibc in the driver (a second checkout's shim): expect what holds with part P's vlibc; part P lands first. STDIN_ONLY_TAGS: see where the tag's
text now lives (src/backend/diagnostics.def has the entry again) and keep what RealTagCoverageTests needs. Driver: S/frozen/q2140/ and, with part P's vlibc,
S/edg-backend-A/q2140/p/out/cerastes. Mutants (your predecessor's scripts are in S/test-mutator/): the comparison always equal; the user's directories not moved; the third reading's failure
taken for equal; the -I refusals off: each killed by at least one test. Report S/test-mutator-report-4.md and hand back.
**Job 2 (when I resume you; it waits for S/frozen/p-v1/README):** part P with the final vlibc, /home/matt/Documents/cerastes/vlibc-cstdlib: shim_fingerprint.py --vlibc ... --all, its self-test, the
28 new tests through run_tests.py with the prover, his kill.py; two more must-fail tests: S/edg-backend-B/p2/prove/route2.cpp and freestanding_shim.cpp; and the line
"python3 scripts/shim_fingerprint.py --all" in test_check_parts.py's DEFAULT_COMMANDS (you have my word: it mirrors check.sh, which the plan extends in this session).
**Your share:** 6 front-end workers, 3 runs with the prover.
