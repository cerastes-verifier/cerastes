# edg-backend-D, report 1: record 0083 item 10 as a comparison (question 2156)
Outcome: built. Every must-fail program named is refused (frozen w3 accepts them), the must-pass ones are accepted, and no existing test or
example changes its outcome under either library. Nothing committed; no expect: line touched. No prover run (front and back end only).
Diff against w3: S/edg-backend-D/d.diff (src/ only; applies to W): two_readings.{h,cpp}, verify_main.cpp, selftest.cpp, diagnostics.def (comment).

## Measured
- --selftest 1786 checks passed, here and on clang4. format.sh: my files conform.
- Refused, by condition: (1) a1 a1b a2 a3k s1 s4 s6 s8; (2) b4v; (3) s5 s7; (4) n5v n6v; (5) a7 a7c f1 f7n f8 t4; B's reading fails: c4.
  f2 f7c c1.c m2 stay refused by the built rule, which stands in front.
- Accepted: oc/ all but o7 (built rule, as before) and o12 (builds nowhere); n4; a -I of vlibc's include, of its shim directory, and of byte
  copies of each, C and C++; 51 one-header probes and ten headers together.
- Flips, clang4, 25,957 runs each, default and --stdlib=libc++: none. The vlibc_source rows that differed are the fixture directory compiled
  into each binary (57 rows rerun each in its own tree: none). The first default run had four real false refusals (fixed, below), rerun: none.
- Cost per run, best of 5, this workstation at load 55-65, ms old -> new: <stdlib.h> C 323 -> 324, C++ 579 -> 653; <string> 4007 -> 4429;
  <iostream> 4977 -> 5140; ten includes 9623 -> 9753. So 0 to +0.4 s, up to about 13%.

## Where I read the rule; please confirm or change
1. `_Pragma(..)`: the output keeps it as tokens and libc++'s headers end with one, so (4) refused `#include <string>` + `#include <cerastes.h>`
   (the four tests: macro_channel_feature_libcxx and stdlib_lc_all_libcxx, with their twins). (4) now looks past it: the token before it must
   still end a declaration (stricter than counting it as a `#` line). The record should name it.
2. (4) as filed lets a `#` line excuse whatever stands before it (`__extension__`, `#pragma ..`, include). Kept as filed. Looking past `#`
   lines too would be stricter; no wrong program found, not tried for one.
3. (3) compares per file, also what F's <stddef.h> yields, and a file of F that B reads without a token differs from one with tokens.
4. (5): "declared by F" is F's outermost declarations, not any token of F's (the prototype); the groups passed over are those of cerastes
   attributes alone (lists and `using cerastes:`), not every group that begins `[[cerastes::` (a gnu::cleanup beside one is compiled).
5. B runs in finish() where the front end accepted and E opened a shim file; its refusal is printed by check_build_reading, after every
   other gate (late errors included).

## Not done, not run
- The rerun of two clock literals (E and B together, 3 tries) has no test: each program with __TIME__ that I tried is refused by another rule.
- Not run: the prover, run_tests.py whole, run_selftests.py, macOS (Apple's declaration shapes read only from memory), an audit.
- Not mine, owed: tests/vlibc must-fail files (sources: the programs above, S/audit-w2-scratch/a/p and S/counsel-2/p) and n4 as the
  twin; verifying.adoc ("Known gap" paragraph, the comparison), error-messages.adoc, encoding.md; record 0083's text for 1.
- late_checks.cpp at w3 is not in format.sh's style (W's is, so it is already dealt with there; not touched).

## Left behind
S/edg-backend-D/{wt,p,run.sh,time.py,d.diff}, frozen/edg-backend-D-w3; clang4 cxxlib-s2: /work/{d-base,d-new,setup-d.sh,flips-nr.py,flips-d2-*}.
Nothing of mine is running. Counsel calls: none.
