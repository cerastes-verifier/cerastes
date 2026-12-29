# test-mutator (fourth instance), report 5 (job 1)
## Outcome: job 1 done and green; the first commit's tree can be cut. Nothing committed. No expect: line of a test in HEAD changed.
## One point where the briefing's premise is false (measured, frozen/w3)
- header_name_command_line.c with NO include is not refused `@ none`: an older rule refuses first (c23 `call_without_contract` at the
  use, with warning implicit_func_decl; c++20 `undefined_identifier`). Fail-closed. So the include is replaced by a bare
  `#include <stdlib.h>` (vlibc_abs behind it, not named by it). That is refused `@ none` AND once at the line that expands ARM; the
  `#ifndef ARM` fallback is removed (it was reported at its own lines too). Expects now: `@ none` and `@ L12`.
- Seen, not pinned: with the fallback kept, the located finding also points at `#define ARM abs` in the skipped group and says the
  macro "is read here". Fail-closed; wording only.
## Changes (files new this session)
- tests/vlibc/negative/header_name_command_line.c: as above; twin line now names the new positive.
- new tests/vlibc/header_name_command_line_included.c (verified, native-ok, c23 + c++20) and its
  negative/header_name_command_line_included_wrong.c (`error postcondition @ L15`).
- tests/scalar/noexcept_literal_operand.cpp: five separate statements, then the sum. Its _wrong twin likewise; line L36 -> L41.
## Ran (frozen/w3, memrun, -j 4; logs S/test-mutator4/)
- every noexcept_* and header_name_* file plus every new or changed test and doc example (159 files): run1.log 272 passed, 2 failed
  (the command-line test as first corrected, c23 and c++20); after the rewrite the three command-line files: 14 passed, 0 failed.
  noexcept pair passed in run1, L41 as written before the run.
- second pass --stdlib=libc++ over the same list: 28 passed, 63 skipped (tied), 0 failed.
- --check-headers 15801/15801; MacroChannelCommandLineTests + RealTagCoverageTests: 6 OK.
- Not run: the other test_run_tests.py classes, run_selftests.py, the full suite, macOS. Counsel: 0 calls. No process of mine runs.
