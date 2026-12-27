# edg-backend-3, report 1: rule (i) holds for system files (question 1715)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Binary `build/cerastes` sha 3dfdf21c (cerastes-fe e89daefa), copy in
`build/ci/s1/edg-backend-3/bin/`. [R] = run or read by me. No counsel call. Nothing committed.

## Changed
- `pp_scan.cpp`: new `spelled_name`; the one detector of (i) (`PpHazards::non_ascii_names`, `read_identifiers`) moved before the
  identifier branch and now also sees `\N{..}` and `\u{..}`; `PpIdentifier::name` there is the macro's name; `pp_may_hold_constant`
  also says yes for `\N{` (comments in pp_scan.h).
- `annotation_checks.cpp`, `report_evaluated_otherwise`, system-file loop: a system file with such a `#define` (used or not) is
  refused at the verified `#include`: "the definition of the macro `X` on line N of the system header "F" holds <cause of (i)>".
  One cause per system file.
- `selftest.cpp`: 5 rows; `encoding.md`: the (i) bullet.

## Found beyond the finding: `\N{..}` and `\u{..}` names verified too [R]
`#define T3_\N{LATIN SMALL LETTER E WITH ACUTE} 9223372036854775808` (also `\u{e9}`, also the escape starting the name) in a system
header, then `#if -1 < T3_é`: verified on 89553b15, clang-21 takes the other branch (probes edg-backend-3/probes/n1..n4). Covered by
the rule's text ("a universal character name"); refused now. Verified files already refused them (0074). The tests agent's
`sysfix_nonascii_ucn.h` uses `\u00e8` only: no golden test pins the braced forms (unit rows do).

## Proofs
- Probes a1, a2, a9, a10, a11, b5, own_name and n1..n4: exit 2 in c23 and c++20 (probes.log).
- Refusals vs baseline: 6,380 common, 8 differ, 29 new. Viper and map files: 33,624 identical, 0 differ, 0 missing, 24 new. All
  differing or new files are this session's tests. **Existing tests that differ: none** (edg-backend-3-flips.md).
- Against the predecessor's own F4 run, 10 more files differ (pp_system_own_condition_*): the tests agent moved those headers since.
- Scan (scan.py; /usr/include, /usr/local/include, llvm-21 and clang 21, GCC 15 and 16, include/, third_party/vlibc): 8,480 files,
  108,674 `#define` lines, **0** with such a name.
- `run_tests.py -j 1` (the four named C tests both modes, macro_channel_libcxx_nested_ok.cpp, the five pp_system_nonascii_*
  negatives): 41 passed, 0 failed (run_tests.log).
- Front end (silicon_timeout hook, before 89553b15 -> after, min/median s): libcxx_nested_ok 6.83/6.88 -> 6.68/6.87;
  pp_value_wraps_ok.c 0.170/0.180 -> 0.170/0.179. No change.
- Build no warning; format.sh --check 167 conform; `build/cerastes --selftest` 1182 passed.

## For the orchestrator: a neighbouring hole, not built (outside (i): no definition) [R]
A SYSTEM header's own condition `#ifdef T3\N{LATIN SMALL LETTER E WITH ACUTE}` with `#define T3 1`: the front end and clang-21 read
one name (undefined), gcc-16 (c23) and g++-16 (c++20) read `T3` and take the other branch. A program using what it selects
verifies in both modes (probes/r1.h, r1v.c). No installed header writes `\N{` (grep of /usr/include, libc++, clang, GCC 16).
Contrived; my recommendation: list it as a residual of the record (system conditions are read for (c), (d) only), no code.

## Not run
check.sh, run_selftests.py, test_run_tests.py (SystemFixtureTests' fixture list grows with the tests agent's headers), lint_viper,
macOS. The preinclude (no position) report is untested.
