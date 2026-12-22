# test-mutator-679b report 6 (M4.6 session 11): Job C, the -D comma self-test and Job B's must-verify files on c3c

## Outcome
**All 49 tests of Job C's list and all 13 of Job B's must-verify files pass on `frozen/c3c`** (after one correction of a pin
of mine), and `CommandLineCommaPasteTests` is 2 of 2. No existing test or expectation changed; `git diff --stat --
tests/annotations` empty; `--check-headers` 11130 of 11130 ok; c3c's SHA256SUMS OK [R].

## The run [R: test-mutator-679b/run_c3c.log, run_c3c.times]
07:01:52Z to 07:04:36Z, `-j 2`, 62 files: 218 passed, 1 failed, 0 skipped, native-ok clang 49, GCC 49.
- The failure: `negative/source_system_condition_predicate.c` in c++20, "the program verified". **The product is right, the
  pin was wrong:** in C++ `_GNU_SOURCE` is predefined, and <features.h> undefines `_POSIX_C_SOURCE` and defines its own
  before any condition reads it (/usr/include/features.h:218-232), so no system condition reads the program's macro.
- Correction (reason in its `Pins` line; **no expect line changed**, still L6): the macro is now `_FILE_OFFSET_BITS`
  (`(64 + 0 * cpu)`), which features.h:427 reads in both languages. Its neighbour `source_system_condition_macro.c` gained
  `#define _FILE_OFFSET_BITS 64` so that the accepted path is exercised in c++20 too. Rerun of both: 12 passed, 0 failed,
  native-ok 2 and 2 (`run_c3c_2.log`).
- No other new expect line needed a change. H1's two errors, H2, H3, H4, the two listed limits, `-DC=u'a'` at `@ none` (one
  error, as I registered) all pass as written.

## Note on H2
`negative/source_system_condition_constant.c` (the audited `_POSIX_C_SOURCE` case) is refused in both modes, but in c++20 by
(c) alone, for the same reason; only its c23 run exercises the system condition. It needs no change.

## CommandLineCommaPasteTests
2 of 2 with c3c's driver (`selftest_c3c.log`, through `selftest_c3c.py`, not a run of the whole `test_run_tests.py`).
`scripts/test_run_tests.py` differs from HEAD (3a69b4aa) by that class alone (44 lines).

No process of mine is left; nothing committed or `git add`ed.
