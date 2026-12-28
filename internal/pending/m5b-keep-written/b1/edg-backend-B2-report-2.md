# edg-backend-B2, report 2: Commit 1 is built and proved; one self-test failure, not Commit 1's (no commit made)

**`run_selftests.py` is not green without exception:** `test_check_paths.Script.test_real_repository_passes` fails on the tracked file `internal/pending/m5b-keep-written/a1/tables/to/micro/nul.cpp` (a Windows device name; from 365e4e492e, half A). Rename it (e.g. `null_literal.cpp`; no `.md` of a1 names it) and rerun that suite (8 s). Everything else passes (test_run_tests 1579 of 1579, 1 skipped).
- Code: `outside_every_macro` (empty chain, or line and column of both places equal; `__COUNTER__` only the chain). whole, LP, NONE and the four split shapes: exit 2 at the back end with the pin's message and line. Library events (3,609) judged as at the pin.
- Proof on S/frozen/c1 against Step 0's tip: VIR self-test files (11,382), .vpr and maps (35,818), verified/error outputs (17,909), refusals in raw text (6,720) and 195 others: all identical. Readings with `-E` (50,046): 8 differ, the two `__TIMESTAMP__` tests (file times).
- `system_pragma_macro_tail_operand_macro.c` does NOT go back to the pin's message: it keeps the tip's ("the macro SF_OP ..."), same category and line.
- Texts: the three done; the comment edit leaves pp_events.cpp's code identical (c1 predates it). The `__LINE__` shape confirmed (pin accepts, cut refuses); told test-mutator-B3 in its state file.
- Tests: 84 passed (the 18 new and the old system-pragma ones); 14,904 headers ok. Static stages green but check_paths (same file).
- The pin is pushed: after `git fetch origin cerastes` in W's submodule, `edg_tree.py check` says clean (I had added the `fork-local` remote there).
- Question 2023's test: `EventsReaderTests.test_a_system_pragma_operators_operand_is_in_its_chain`.
**Files of Commit 1:** `third_party/edg` (staged); `src/backend/{register_attributes,pp_events}.cpp`; `internal/il-inventory.md`; `scripts/test_run_tests.py`, `tests/README.md`; `scripts/testdata/system_fixture/include/sysfix_pragma_operand.h`; the 8 headers and 18 tests in `S/edg-backend-B2-commit1-new-files.txt`. The other modified files (verifying.adoc, records, handoff, questions, internal/pending/.../b1/) are yours.
**Not run:** full check, walker listing comparison, Silicon over the corpus (no .vpr differs), macOS. check_paths sees tracked files only: rerun it once your filing is staged. Counsel: 0 of 3.
