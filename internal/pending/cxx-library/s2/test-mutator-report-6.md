# test-mutator (fourth instance), report 6: the feature-test edit, and job 2 part 1 (record 0083 item 10 as a comparison)
## The first commit's edit
config_read_cpp_feature_test_unlisted.cpp reads `__cpp_lambdas` (200907 g++-16, g++, clang++-21); no other new test reads a name of q2040/kept-F.txt.
Run with prover (frozen/w3) with its twin: 6 passed; --check-headers 15826/15826 ok.
## Job 2 part 1: done. 32 files, list S/test-mutator4/c2-files.txt (NOT for the first commit)
- 13 must-fail (tests/vlibc/negative/header_name_build_*), 6 verified with a `_wrong` twin each, 7 headers in tests/vlibc/headers/.
- With D's build (wt/build at 15:23, sha 28bc47bf20f5): 53 passed, 0 failed; --stdlib=libc++: 5 passed, 6 skipped (tied), 0 failed.
- With frozen/w3 all 13 must-fail programs VERIFY with the prover (c2-w3.log): no older rule refuses any of them first.
- WRONG ARTIFACT: S/frozen/edg-backend-D-w3 is the w3 base (copied 14:35, before the diff; no new message in it). Do not use it as D's.
- Compilers (claim false in all 13 under the default library): `arm`/`f` returns 2 (forwarder_arm, own_namespace, macro_argument,
  macro_argument_closed, seq_tag, declared_later, reading_fails), 7 (own_vlibc_abs, formed_in_header, formed_fewest), 1 (in_namespace,
  in_block with gcc-16/clang-21); only_file: 2 with g++-16/g++, 1 with clang++-21.
- Conditions: (1) forwarder_arm, declared_later; (2) only_file; (3) own_vlibc_abs, own_namespace; (4) in_namespace, in_block;
  (5) macro_argument, _closed, formed_in_header, formed_fewest, seq_tag; B fails: reading_fails. Each message checked.
- Verified: guarded_headers, pragma_once, cerastes_group (the three projects), linkage_brackets (n4, platform: linux), pragma_line,
  library_header (libc++'s `_Pragma` end, second pass).
## Lines I changed after the first run (my own, uncommitted tests)
- declared_later: predicted (5) at the use; it is (1) at the later `#include <string>`. So NO test reaches (5)'s "declared by a
  system file only later" clause through the driver; D's selftest has it over written outputs.
- macro_argument_closed: the report stands at L11, where the invocation closes, not L10 where `namespace cerastes` is written. For D:
  the text says "at the program's own token".
- six tests tied to libstdc++ (their forwarder/guard tricks do nothing under libc++, and macOS has only libc++).
## Not as briefed / to know
- A `_Pragma` written by a program file (own header too) is refused by record 0074 item 18: only a system header can end with one.
- The self-test of F's outermost names is D's (selftest.cpp test_build_reading, C and C++, exact list; --selftest 1787 passed; the harness
  runs --selftest). I added no second one: the driver prints the names nowhere. DRIVER_SELFTEST_MIN is 94, so it guards little.
- D's d.diff (15:24) makes a `#` line no longer excuse in (4); orch/0083-10-final.md still says it does. No test of mine depends on it.
- Not run: the -I user directory cases of counsel's list (not in your list), macOS. No process of mine runs.
