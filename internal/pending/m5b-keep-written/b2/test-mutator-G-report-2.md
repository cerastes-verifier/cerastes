# test-mutator-G, report 2 (M5b keep-written b2), 15:30 New York

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, M = S/test-mutator-G.

## Results on the final asm4 (real harness on the merged tree: refusals, Silicon, native-ok; M/asm4-runs.sh)
- 127 draft files (sets c7, 2029, 2034, commit3, c5, back): 210 passed, 9 failed.  All nine were `set_but_not_used` warnings in runs that
  reach Silicon, in E's and F's files (their runner did not look at warnings there; each would have failed at its commit).  Fixed by
  reading the variable on the `return` line (same values, expect lines and line numbers); rerun of the nine: 23 passed, 0 failed.
- Every predicted line of my own files held on asm4.  One changed, by my own header edit: `reject_decltype_of_a_library_member.cpp`
  L15,16 -> L16,17.  No existing test's line moved.
- Self-test classes (45 tests): OK (`SystemFixtureTests` failed once in my copy of the tree because of its path; OK under the build's).
- `--check-headers`: 15798 of 15798, 0 orphans.
- The renamed file's header says that C7 (i) refuses it whatever the attribute; measured: without `noreturn`, the same two lines.

## The alias pair (from asm5 on)
asm4 refuses `Node_t{}`, `P{}` wrongly; asm5-try accepts.  `empty_braces_of_a_structure_alias.cpp` (typedef, alias, alias of typedef,
alias of an unnamed structure, and the structures' own names `Node{}`, `S{}`, `Unnamed{}`): harness on asm5-try passes; native-ok, `main`
returns 0.  Twin `..._wrong.cpp`: error postcondition L12,13 on asm5-try.  Refused row
`reject_empty_braces_of_a_computed_structure_alias.cpp` (`std::conditional_t` of two structures): L15 on asm4 and asm5-try; the front end
picks the overload that returns 1, both compilers 2.  p3base refuses that line by the older template-instance rule, so its premise is the
compilers alone.

## What no test holds (corrected for X's self-test cases in src/driver/selftest.cpp)
The self-test holds what I had listed as untestable: class heads, ctor initializer lists, const/override/final and lambda bodies,
`return {}`, a class template's `X<..>{}`, a name that nothing explains, a system header's own braces.  Still held by nothing:
- C7 (v), the scan: the keyword list's words that no case or row names (`delete`, `co_await`, `co_yield`, `typeid`, `not`, `compl`,
  `or`, `xor` and the other alternative spellings).  `compl Y{}` and `not Y{}` can stand in a verified program: dropping them would let
  one through unseen.  The system-file skip's third condition (the name in the program's file, the braces from a system header).
- the encoder's facts (the self-test uses a table written by hand): recording of functions' names and of a class template's name; a
  missing table (exit 3).  Fields are held by `.x{}` in empty_braces_that_hide_no_type, classes by the alias file.
- C8: (a)'s unnamed namespace (no source names one in a directive), (c)'s function template (a template as a value is refused itself).

## Owed
The short rerun on asm5 (`M/asm4-runs.sh asm5`).  Not run: each commit by itself, the whole run_tests.py, run_selftests.py, lint_viper,
format.sh, mutation by code.  Counsel: 0 of 1.
