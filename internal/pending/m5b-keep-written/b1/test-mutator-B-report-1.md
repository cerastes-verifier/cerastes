# test-mutator-B report 1 (M5b keep-written b1)
**Outcome: drafts written for all 62 rows (46 new entries, 16 existing tests), the forms beyond them and the must-verify programs. No expect line is confirmed by an encoder: no `cerastes verify` was run.**
All under S/drafts/ (S = build/m5b-keep-written/b1): tests/ lands at the same paths; later/ waits; scripts/testdata/ needs your word.
- Rows, test and line each: S/test-mutator-B-rows.md. C1 (a)-(f), C3 (i)-(v): S/test-mutator-B-rules.md. Existing lines that change: S/test-mutator-B-flips.md (8 files).
- Rows 21, 22: variants without the write behind the array (contract true at the tip), with T12's other five functions: reject_constant_dropped_compare_bound_wrong.cpp.
- The 17 rows with a test match their rows; only row 21's (T12) loses its program to error 175.
- Must-verify: constant_written_forms.{c,cpp}, constant_written_library_filesystem.cpp, generic_keyword_longer_name.c, each with an error twin. R6's q015, q064, q90 and `<condition_variable>` are existing tests.
- `__generic` (2016): 4 C++/C files of must-fail, variable arms. 2011: __FILE__ family (p_check.c form, C23 and C++20), name lengths and bytes. 2017: three drafts in later/.
- 2014: tests/annotations/warnings/pop_macro_redefined.c (`static_assert(N == 1)`): run, fails at the pin's front end, passes at the tip.
## Needs your decision
1. later/pop_macro_redefined_{ok,wrong}.c (pop1.c, pop.c) cannot be headers today: EDG warns `bad_macro_redef`, not in VERIFY_WARNING_TAGS, and pop1.c cannot be native-ok (gcc warns). Add the tag with a self-test (scripts/, not mine), or keep only the front-end pin (my recommendation).
2. Two new fixture headers, scripts/testdata/system_fixture/include/sysfix_{generic,computed}.h: not my directory.
## Run
- Tip front end (frozen/tip/cerastes-fe, driver-like diagnostic options, no vlibc shim dirs) over the drafts; g++ 16 and clang 21 (libc++ too) answers for the rows and most others; native-ok compiles of the positives; `--check-headers` on a scratch copy with the drafts: all ok.
## Not run
- `cerastes verify`, run_tests.py on the drafts, run_selftests (SystemFixtureTests included).
## Doubts, to check first with edg-backend-C's build
- reject_constant_function_name_bytes_wrong.cpp b3 and func_name_bytes c2 (`__builtin_strlen` of a name): C3 (iv) lets the decay into a call, so only a reader that asks C1 of the bytes refuses it.
- Rows 35, 36, 50: written as `side_effect_not_evaluated` alone (today's); C6 may add or replace with `unsupported_expression`.
- Rows 27, 29, 47, 48: two lines, without `internal_inconsistency`.
- Guessed lines: explicit(bool) (refusal never seen), the system-header object, template arguments (today's `unsupported_type` may come first), `__generic` once-per-line.
- reject_constant_dropped_compare_bound_wrong.cpp: the lines rest on verify.tsv's pattern, not on these programs.
## Not written
- A redefined libc++ macro between push and pop (C5: briefing 2). `arr[COND].s`, a member of a temporary with default initializers: the front end kept the expression in my probe. Miss forms: type requirement, lambda enumerator, 1,000-element list, C++ file-scope `(P){..}`.
Counsel calls: 0 of 3. Nothing of mine is running.
