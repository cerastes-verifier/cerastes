# edg-backend H, report 1: rule (6) on J1 with Audit X6's order (x9). NOT approved (Audit X7); does not land tonight. Nothing committed.
S = W/build/cxx-library/s2; H = S/edg-backend-H. State and how to go on: H-state.md.
## Outcome
Rule (6) is merged onto J1 (2206e614ad) and X6's items 1 to 4 are built; X7 refuses x9 for over-refusals that come from the shape of
the paste analysis (22 of 86 everyday programs) and one contrived hole in the comma rule. Nothing more was fixed.
Hand-in: H/rule6-on-j1.diff (x9, 27 files, +9441 -114), H/x6-fix.diff (x9 over h1), H/x9-on-x8.diff, S/frozen/{j1,h1,x8,x9}.
## Ran, on x9 unless said
- build -Werror; --selftest 5828 (5810 = 2284 + 3526 at the merge, +18 rows); format, table --check, stdlib_macros (0 differences),
  test_stdlib_macros 33, shellcheck check.sh.
- test_check_parts: whole suite 83 tests, 4 failures because I copied test files into the tree while it ran; the failed class
  (PrTierPartsTests, 8) rerun on a still tree: OK. The whole suite was not rerun.
- 65 config_differ_* files by the hook, both libraries: 111 + 58 runs met. 153 files that hold `##`: 277 + 145 runs met, no flip.
- Prover (one at a time) only on the h1 merge: the 9 then-positive config programs, 15 runs, proven. NOT run on x8/x9.
- Programs: H/table.tsv (name, J1, h1, x9: X3's and X6's). Accepted ones whose compilers differ: b3, b3x, b4 (paste consumes htons,
  open), h1 (defines __bswap_16 itself), h5, h6, h7 (X6 finding 4, open), x3 kd.cpp (stated). audit-x6 ordinary 45: newly refused
  against c2b 01 02 22 (#ifndef static_assert/FLT_ROUNDS/thread_local), 24 (#ifndef htons), 08 21 29 (limit beside helper paste),
  27 (__cpp_constexpr).
- X6's fuzz on the items 1-4 build (static comma rule, x8's): paste 6,580 read, 468 leaks, 0 missed; -O 4,576 read, 632 leaks, 0 missed.
  The fuzz for x9 (H/fz/fuzz_z.py, with formed and deferred comma macros) was stopped unfinished: no result.
- Wide run and flips J1 against x8: STOPPED at 13,000 of 26,302 default runs: 0 unmet, 0 flips; libc++ not run (H/wide-default.log).
Not run: Viper lint, run_selftests whole, test_run_tests, libc++ wide run, config prover on x9. No counsel calls.
## Which part of rule (6) could land without the paste analysis
In: the measured table (groups I, F, O) with its generator and measurements; names refused where read (direct, reached, records,
-D; platform aliases; `__cpp_concepts` in code); names refused in conditions (with the defined/#ifdef operand fix); formed names
judged by the readings' tokens; and, as they use no paste analysis, the program's #define/#undef of a spelled name that headers
are written with (a VALUE difference: redefining INT_MAX changes gcc's UINT_MAX alone) and the own -O entity followed by `(`.
Out: report_pasted_spellings, PasteFacts, WrittenCalls in macro_channel.cpp (lines 1365-2178, 813 of its 862 added lines), its one
call in report_config_macro_reads, and their selftest rows; kOtherSpellings stays as data (the define rule reads it). Files: the
27 of the diff, macro_channel.cpp/h shrinking to about 70 added lines. Size: about 1,500 added C++ lines in src (about 200 of them
selftest; pp_text_tokens stays, the condition and call checks use it), the generated table 3,977, scripts and measurements about 3,100.
Tests: 13 of the 65 files expect config_macro_read from the paste analysis alone and leave with it (paste_{char_max,int_max,unparen,
digit,predefined,applied,alias,object_alias,finished_by_text,climits,deferred_comma,deferred_define}, opt_formed_by_alias); the
`_wrong` twins stay. That this smaller build passes the other 52 is my reading, not run.
Over-refusals that REMAIN in it: X7 finding 4 (`#ifdef __cpp_constexpr`, static_assert, structured_bindings and kin, presence
tests refused though all define them); X7's own `enum { bit_DE = 1 }` without <cpuid.h>; X6's stated condition refusals
(#ifndef static_assert / thread_local / FLT_ROUNDS, `#ifdef _mm_*`, #ifndef htons after <arpa/inet.h>, __cpp_constexpr read).
GONE with the paste analysis: X7 findings 1, 2, 3 and X6's 08, 21, 29 (helper paste beside a limit).
OPEN then, to state: a paste or a string that sees a spelled limit (question 2154's wrong programs, as on c2b) or an -O name
(X6 b1-b4, l2); the comma holes cease to matter.
