# test-mutator (second instance), report 2: job 1, the tests of question 2129. DONE, uncommitted.

**Outcome.** 24 test methods, both modes, all pass on the frozen q2129 driver and on W/build; no wrong program found accepted.

## For the commit
- `scripts/test_run_tests.py`: class `UserHeaderPassedByTests` (from line 24625) and the `STDIN_ONLY_TAGS["user_header_passed_by"]`
  entry (line 22088). No existing expected value changed. The same file also holds part T's hunks (Commit 1's), not landed yet.
- `scripts/shim_fingerprint.py` is job 2, unfinished: **not** part of this commit.

## What the tests hold
- Items 1 to 8 of edg-backend-A's list and 10 to 13 of yours; the rows of its probe table; audit T1's irow program (skipped by name
  without both libstdc++-15 and -16).
- 12 and 13 use the Addition's program (`int a[1]`, `#ifdef EXIT_SUCCESS ... return a[1]`), C, and C++ under the default, libc++
  and libstdc++; 13 with `<vlibc/stdlib.h>` and bare `<stdlib.h>`.
- Beyond the lists: each condition (ii), (iii) alone; "given twice" through a symlink; a pipe behind the shim with the platform's header
  read first (the only route by which the exemption could open it and hang); a copy of a platform header is not vlibc's; libstdc++'s
  `bits/c++config.h`; `-I` of a system directory gives the older error alone. Platform paths come from `--cerastes_print_edg_command`.

## Mutants (verify_config.cpp edited, linked in my scratch against the frozen source's objects; `test-mutator/mut/mut.py`, `run.log`)
- Your three: check taken out (and the part-T-only driver `t1`), "same bytes" always true, exemption over every search directory: killed.
- Eleven more: no exemption, no (i), no (ii), no (iii), no dedup, pipe opened behind, first name only, first `-I` only, and three
  fail-open turns (unreadable, special file, stat error): all killed. `pipe opened behind` survived at first; the row above kills it.

## Run
- `test-mutator/uh.py <env> UserHeaderPassedByTests` on frozen/q2129: 24 OK. `test_run_tests.py` UserHeaderPassedByTests
  RealTagCoverageTests TagCoverageTwinTests on W/build: 32 OK. `run_tests.py --check-headers` 15564/15564, 0 orphans.
- No prover run (the regeneration hook). NOT run: the whole of test_run_tests.py, check.sh, macOS.
- Counsel: 0 calls. No process of mine runs.

## Seen, not acted on
- With the documented flags (`-I <vlibc>/include/vlibc`) verify prints EDG's "Command-line warning #1819-D: ... both a system and non-system
  include directory" with the accepted program (the pages may want a word).
- Rule fails closed where `-I <shim>` comes with a `-I` directory holding a copy of the platform's `<stdlib.h>` (it differs from the shim).

## Jobs 2 and 3: state (for my resume)
- `scripts/shim_fingerprint.py` written and runs (720 forms over rows, 4356 runs, about 1 min with 8 workers); ALLOWED table in it; forms
  with your pairs; `--vlibc DIR`, `--forms`, `--rows`, `--all`. NOT yet: its self-test, check.sh, a run on the 2139 text (vlibc-cstdlib
  still held the old forwarder at 01:55), p-v1.
- **Needs a line that is not mine:** `scripts/run_selftests.py` `SUITES` must list `test_shim_fingerprint`, or the check is red. Say who.
- **Question, soundness/rule text:** libc++'s wrapper guard `_LIBCPP_STRING_H` is not in 2130's list (0083 item 4 (c) names `_STRING_H`,
  `_STDLIB_H`, `_GLIBCXX_STDLIB_H`). With it predefined before `<string.h>`, cerastes sees `memcpy`, `strlen`, `size_t`, `::nullptr_t` and
  about 394 macros, `__GLIBC__` and `__GLIBC_MINOR__` among them, that no build has (vl-fix run: `test-mutator/fp-libcpp-string-h.txt`).
  Reserved name, so of 2130's kind, but `#ifdef __GLIBC__` is ordinary code: it takes another arm here. No program run with the prover.
  My recommendation: ask edg-backend-B2 whether the shim can take size_t without libc++'s `<stddef.h>` wrapper; else name it in 2130.
