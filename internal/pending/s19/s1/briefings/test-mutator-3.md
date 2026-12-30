# test-mutator-3, briefing 3 (Part A's tests into the tree)

Read `$S/briefings/common.md`; record 0086 items 1 to 5 and "Tests"; `$W/tests/README.md`; `$S/test-mutator-2-report-1.md` and its state file. Role `test-mutator-3`, state `$S/test-mutator-3-state.md`, report `$S/test-mutator-3-report-1.md`. You own `tests/` (new files only).
1. Read the drafts of Part A in `$S/tests-a/` once against the record as amended (item 1: a call whose rows stand before another call of the same expression keeps the written-out text), and add a pair for that: `keep(p) == keep(p)` with a read of `*p` afterwards verifies; its twin (the callee keeps, the caller then writes `*p`) fails `permission` (`$S/c2-p/unseq_keep_rd.c`,
   `$S/lane-runs/il-c3-new/`). Then the pair that nothing measured: ten calls over one list rooted at a parameter.
2. Run each draft once on the lane with the binary named in the call, C23 and C++20, at most 2 jobs, timed. An `expect:` line of a NEW test may be corrected after its first run (question 160): list each correction with the reason; a must-fail twin that verifies is a STOP, and so is a must-verify program that fails for a reason you cannot explain from the record.
   Limits: over 120 s alone in either mode, make it smaller or move it to `tests/long/` with a short twin in the default tier.
3. Then put them into `$W/tests/memory/` and `$W/tests/memory/negative/` (untracked, not staged), check the headers with `scripts/run_tests.py --check-headers`, and compile the ones marked `native-ok` with `$S/tools/tm_native.sh`.
4. Hand back the table: file, expected, outcome and seconds per mode; what was corrected; for each must-fail twin the row of the emitted Viper that fails (its category and the item it pins).
Part B's drafts (`$S/tests-b/`) wait for Part B's build: do not run them now.
