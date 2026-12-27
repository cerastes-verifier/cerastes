# edg-backend-4, report 1: Audit F2's B1 and B2 closed

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. Final binary `build/cerastes` sha 5eef1beb (cerastes-fe 5744d491),
copy in `build/ci/s1/edg-backend-4/bin/`. 376fc018 is superseded (it had the B2 regression). [R] unless marked. No counsel call.
Nothing committed.

## Changed
- `pp_scan.{h,cpp}`: `pp_raw_lines` / `PpRawLines` (helpers `raw_condition_end`, `raw_names`, `raw_constants`, `raw_definition`);
  `spelled_name` returns the end offset; `pp_may_hold_constant` also says yes for any null character (comment updated, S3).
- `annotation_checks.cpp`: the system-file loop judges the reader's lines, then the raw ones; (i) from either reading. New
  `line_pastes_checked` replaces the plain `balanced_lists` condition of the 1708 exemption (B2).
- `selftest.cpp`: 22 rows. `encoding.md`: the (c), (d) bullet.

## B2: which change
Not `refused_paste(...).empty()` (it refused the program's `SYSFIX_CFG` standing for `SYSFIX_UMAX`). `line_pastes_checked`:
`checked_pastes_only` for every name on the line, and a pasting macro named on the line itself must be a `known_constant_macro`
for the number after it (a bare one withdraws the exemption).

## Where it refuses more than the rule's words
A null character counts as blank everywhere, so also in a splice (GCC's); a number is judged at every digit after no ASCII
identifier character; names include ASCII pieces around high bytes; `defined` operands and comment words are names (so a comment
on such a line that names a pasting macro withdraws that line's exemption); (i) reads comments inside a parameter list.

## For the orchestrator (record text, not mine)
Record 0011 says "exempt only where the line reaches no paste that (f) would refuse". Built: "only where every paste the line
reaches is a checked `n ## S`", as your message says. Read literally, (f) also refuses a checked paste reached by another route
than its accepted forms, a program macro included. One sentence should say which.

## Proof (all on 5eef1beb)
- Build no warning; `format.sh --check` 167 conform; `cerastes --selftest` 1204 passed.
- Probes N1, N2, H1, H2, B2, c23 and c++20: accepted (exit 3) by 3dfdf21c, refused (exit 2) now (`probes-full.log`). Messages:
  N1, H1: "the condition on line 1 of the system header F holds the integer constant `9223372036854775808` ..."; H2: line 3;
  N2: "the definition of the macro `SFD_é` on line 1 of the system header F holds a macro's name ... outside ASCII";
  B2: "the replacement list of the macro "SFD_C1", which the condition on line 8 ... reaches, holds the integer constant ...".
  No probe header is left in the fixture directory.
- Differentials: refusals 6,380 common, 8 differ, 39 new; Viper and maps 33,624 identical, 0 differ, 0 missing, 24 new.
  Against edg-backend-3's run: 6,409 common, 0 differ, 10 new (the five raw tests). **Existing tests that differ: none**
  (`edg-backend-4-flips.md`).
- `run_tests.py -v -j 1` (tests/scalar of git status, pp_value_wraps*, libcxx_nested_ok.cpp): **111 passed, 0 failed, 0 skipped**,
  `pp_paste_system_constant_use_ok.c` verified in both modes, its twin and `pp_system_raw_brackets.c` pass.
- Header scan (`scan/rawscan.cpp`, both readings of pp_scan.cpp; /usr/include, /usr/local/include, llvm-21, clang 21, GCC 15, 16,
  include/, vlibc): 8,393 files, 0 with a NUL; 19,971 condition lines for the reader, 20,023 raw; **no `#if`/`#elif` constant and
  no `#define` of (i) found by the raw reading that the reader did not**. Reach by raw names, with the real IL: programs that
  include the C headers (c23, also `_GNU_SOURCE`) and the libc++ headers (c++20) are accepted before and after.
- Front-end time, c++20, min/median s, before 3dfdf21c -> after (load 17): libcxx_nested_ok 6.73/8.98 -> 6.76/8.73;
  pp_value_wraps_ok.c 0.209/0.224 -> 0.208/0.225. No change.

## Not run
check.sh, run_selftests.py, test_run_tests.py, lint_viper, macOS (Apple's headers). A preinclude's report is untested.
