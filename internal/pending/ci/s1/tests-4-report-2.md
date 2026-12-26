# tests-4, report 2 (CI side session: tests of Audit F3), 2026-12-25 22:22Z

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Nothing committed. No counsel call. [R] = run by me.
old = 5eef1beb, new = 11c04f34 (BUILT-C).

## New
- scripts/testdata/system_fixture/include/sysfix_raw_comment_in_false.h, sysfix_raw_raw_string.h
- tests/scalar/negative/pp_system_raw_comment_in_false.c (c23, c++20), pp_system_raw_raw_string.cpp (c++20)
- expect: `rejected cerastes-ambiguous_source_text @ L8` in both; held on the first run, none corrected.

| case | old [R] | compilers | new, at L8 |
|---|---|---|---|
| F3-1 comment_in_false | verifies `r == 1`, `r == 0` fails (c23, c++20) | gcc-16, clang-21, g++-16, clang++-21: `f()` returns 0 | condition on line 5 of the header holds the integer constant `9223372036854775808` |
| F3-2 raw_string | verifies `r == 1`, `r == 0` fails (c++20) | g++-16, clang++-21: returns 0 | condition on line 5 of the header, "which holds a raw string's prefix before a quote" |

## The two null-character tests
pp_system_raw_null_{condition,define}.c are now refused by the outright rule, same tag and line: "the system header ..., which
holds a null character (first on line 4; ...)" (c23 and c++20). Changed: their `Pins:` line only. No `expect:` change.

## Final runs (11c04f34) [R]
- run_tests.py -v -j 1, 55 files (tests-4/final-files2.txt): `160 passed, 0 failed, 1 skipped, native-ok runs: clang 28, GCC 28`
  (second try; the first met another runner's lock). The skip is the macOS register test. report 1's regression
  (pp_paste_system_constant_use_ok and its twin) passes.
- --check-headers: `14090 of 14090 headers ok, 0 orphan golden files, 1 skipped`. check_paths.py: pass.

## Gap, for the orchestrator (no file added to the tree)
With a null character refused outright, pp_system_raw_null_define.c no longer reaches rule (i): **no test now exercises the raw
reading's finding of a `define`** (decision 0067). A candidate is proven: tests-4/candidate_sysfix_raw_hidden_define.h with
tests-4/hidden_define.c (the definition of `SYSFIX_RAW_é` after `#if __has_include/**/(<sys/*types.h>)` / `#endif`).
3dfdf21c VERIFIES `r == 1` (c23, c++20), the four compilers return 0, 5eef1beb and 11c04f34 refuse it with rule (i)'s message.
To add it: header sysfix_raw_hidden_define.h, test pp_system_raw_hidden_define.c (the include moves to L8), 29 headers.

## Fixture list (28, sorted) for SystemFixtureTests
sysfix_has_{alias,args,cfg,operand,own,param,tail,wrapper}.h, sysfix_nonascii_{function,object,parameter,ucn,unused}.h,
sysfix_own_condition{,_character,_elif,_if,_reached,_steered,_use}.h,
sysfix_raw_{brackets,comment_in_false,has_include_slashes,has_include_star,null_condition,null_define,raw_string}.h,
sysfix_stdint_shapes.h. Prefix `sysfix_raw_` is tests/scalar. raw_string's test is a `.cpp`: the area check reads
`rglob("*.c")` only, so **it must read `*.cpp` too**, else that header counts as used by no test.
At 22:22Z test_run_tests.py and .gitattributes already carry the `sysfix_raw_` prefix, `-text` and the byte rows; its list still
has the 26 names (another agent's file; not run by me). No probe header is left.
