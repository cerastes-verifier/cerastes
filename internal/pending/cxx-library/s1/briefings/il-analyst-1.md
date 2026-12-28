# il-analyst, briefing 1: Step 0's comparison of the tests under libc++ and libstdc++

Read first: S/briefings/common.md; the plan's section 1 (all of it, the two tables and "No change, measured") and section 3, "Step 0";
planning/README.md, 3 ("The tests" and "The last comparison"). Role name for paths: il-analyst. You edit no file of the repository.

**Goal.** The outcome table that the owner's approval 2106 hangs on: which tests change when Linux reads libstdc++, measured on
today's base. He approved exactly the changes of the plan's section 1. Everything else that you find becomes one question to him,
so the table must be complete and each row must carry its evidence.

**What has changed since the planning** (half B of "keep what was written", S15, S18, M4.5e3 are in the base):
- reject_mode_query_names.cpp keeps its name; two units moved to reject_mode_query_identifiers.cpp and
  reject_mode_query_names_static_assert.cpp. reject_constant_dropped_bound_wrong.cpp keeps its name with one line (error 175); its six
  units are in reject_constant_dropped_compare_bound_wrong.cpp. reject_constant_dropped_sizeof_wrong.cpp has one line more.
  (All under tests/scalar/negative/.) Read them; a split-off file may need the same tie to libc++ as the file it came from.
- record 0084 refuses more forms over library values than before (its C1, C6), so messages of old rows can differ.

**Do.**
1. While edg-backend-A builds (wait for S/bin/README, which he writes last): re-point diff_run3.py and harness3.py; list the C++-mode
   tests that include anything and that are new or changed since 9ee8ac2ba2, and those among them that reach a C++ library header.
   Count the tests of the comparison against run_tests.py's own discovery: say what is left out and why.
2. The comparison without the prover, base-v1 against x-v1 and x-s16, every C++-mode test that includes anything (about 7,900 or
   more), exit status, diagnostics, Viper and map. A sanity run first: base-v1 against W/build/cerastes over 50 tests gives no difference.
3. The prover (S/tools/memrun, run_tests.py by the re-pointed harness) on every test that differs, under both x-drivers.
4. The goldens under tests/il/ and the frontend-ok, frontend-warning and walker tests that include a C++ library header, under both.
5. **The table,** S/il-analyst/outcome.tsv and in the report: one row a test: file, what differs, expected outcome holds under
   libc++ / under libstdc++ 16, in section 1 (which row), "differs but holds" list, or NEW. For each NEW row: the cause in one
   sentence, traced to the header or macro, and what you would propose (a tie, a counterpart, nothing), with no edit made. State
   also which rows of section 1 no longer occur, and each `expect:` line of a section 1 file that has changed since the plan.
6. The two self-test rows that the plan names in scripts/test_run_tests.py (search by the test names; the line numbers are old) and
   the pinned copies of ci-linux.sh's lines: do they still exist, and does any other self-test read a libc++ name, path or guard?
   By reading (`grep` for libc++, _LIBCPP, __1, c++/v1, cstdlib), with a list.

**Stops (report at once, go on with the rest):** anything new under libc++ with the exact forwarder but the guard test
(tests/vlibc/negative/reject_guard_defined_before_stdlib.c); a must-fail test that verifies under either library.
**Your share:** 8 workers without the prover, 4 with it.
