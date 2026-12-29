# test-mutator (second instance), report 2
W = .claude/worktrees/cxx-library (nothing committed). Outcome: items 1-6 written; three hand-ins still open; one question first.

## Needs you: one of the five 2151 edits is not legal as written
`tests/vlibc/exit_redeclared_after.c` with `// mode: c23` is a bad header ("a .c test under tests/vlibc/ must run in both modes ... or carry
`// c-only:`"), so it and `negative/exit_redeclared_after_removed.c` and `negative/reject_reserved_exit_before_stdlib.c` (they twin it) fail
`--check-headers`. All five keep their outcomes under the verifier. NOT made (beyond the approved block). Fix that moves no line: in the two
tests, append the second comment line to `// Pins:` and write `// c-only: C++ refuses a redeclaration without glibc's noexcept` in its place.

## Open
- Item 10 is not in W: its must-fail tests and doc `header_name_rejected.c` verify today (as they must); tag `verifier_header_name` unknown.
- Question 2152 edit: waiting for your word. check.sh line and test_run_tests.py class: the predecessor holds both files (runner.lock held).
  check.sh, step "edg configuration", after shim_fingerprint: `  python3 scripts/stdlib_macros.py`.
  Append `S/test-mutator2/success_line_tests.py` (class SuccessLineTests, 2 tests, run OK here) to scripts/test_run_tests.py.
- The harness itself has NOT run my files (lock). Runs were by `S/test-mutator2/probe.py`; it does not compare file paths. native-ok: syntax only.

## What stands (today's build, libstdc++ 16 and libc++ 21)
Switch counterparts (values, macro channel, LC_ALL both libraries, streamoff, catalog, mode queries: the four helpers), other-row refusal,
`#include_next`, exception specification, four feature-test names, `library_types.cpp` ("1 function": your page is right), 2151's new tests.
Script `scripts/stdlib_macros.py`: 387 header/row units, 903 runs, 40 s at 8 jobs, 0 unlisted; self-test 19 OK; 20 of 20 hand mutants killed.
4 test mutants (tie swapped x2, row 15 -> 16, enumerator -> literal) all change the outcome. One SUITES line in run_selftests.py.

## Expectations or programs changed after a run (all in files new this session)
- reject_mode_query_names_libstdcxx: error L53 -> L54, warnings L52 -> L53 (I transcribed the original's lines wrongly).
- Listed front-end warnings added: namespace_inline, include_next_quoted, exception_spec_puts_added (lines move by 1).
- include_next_spellings: moved into a header (primary-file warnings; my `// <- here` had broken the line splice).
- lone_quote: comments removed from the two lone-quote lines. feature_test_names: `return 1;` -> `;` (unreachable warning).
- header_name_second_opening: reads moved into headers (a `#define` above a user header is another rule's refusal, record 0076).
- header_name_undef: `CERASTES_ENSURES` -> `cerastes_old`, because `annotation_macro_changed` already refuses the former, which is pinned in
  `header_name_undef_annotation_macro.c`. header_name_define reads `cerastes_old` (else the two builds agree).
- namespace_qualified: a declaration (a definition is refused earlier). member_of_namespace: no annotation (native-ok is required).
- Removed: exception_spec block/friend (your word) and noexcept_false (the front end's own #536).

## For your judgement
- Item 10 lines I chose where the record is open: namespace through `-D` or a macro (namespace line / `#define` line); quoted_after_shim pins a
  "refused though right" case (the build does define CERASTES_H there).
- stdlib_other_row_*: tied to libstdc++-16; a host with row 16 and no row 15 FAILS instead of skipping (no mechanism; this machine has both).
- stdlib_macros' lists are measured on this toolchain only. CI profiles (clang 20/22, gcc 14/15) and macOS can show unlisted names: red until
  measured. libstdc++ 14's f128 entries are step 0's, not re-run. Question 2040 not included (no il-analyst-2 report yet); names it puts on the
  closed list make my g++-header entries stale: delete them then.
- Native demonstrations: item 10 programs print the other arm (gcc 16, clang 21); `__cpp_modules`/`__cpp_lib_modules` 0 in four builds;
  `noexcept(abort())` after a bare redeclaration: g++ 0, clang 1; incnext/p.c: clang reads the file beside. None made for item 5.
- counsel: not called.

## After main's decisions (items 1 to 3)
- 1: `// c-only:` in the two exit tests (second comment line folded into `// Pins:`, no line moves). --check-headers: 15766 of 15766 ok;
  check_parts verify ok. reject_reserved_exit_before_stdlib.c needed no edit.
- 2: the four stdlib_chosen_row / stdlib_other_row files are removed. Class OtherCxxLibraryReadTests (5 tests, run OK here: primary file, user
  header, both lines, symbolic link, own row) is in S/test-mutator2/other_row_tests.py, its tag entry in tag_reason.py: NOT yet in
  test_run_tests.py (not handed to me). Until appended, RealTagCoverageTests is red for `other_cxx_library_read`. Under the other row the two
  files of a family are `__undef_macros`/`__cxxabi_config.h` (libc++) or `version`/`ciso646` (libstdc++): `__config_site` named by path gives
  the front end's own pragma errors.
- Context about 400k: 4 and 5 are for a third instance; S/test-mutator-2-state.md says what and how.
