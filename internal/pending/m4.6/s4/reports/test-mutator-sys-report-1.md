# test-mutator-sys report 1 (question 628's tests; written, pre-registered, NOT run)

Outcome: all files written; `python3 scripts/run_tests.py --check-headers` in the question-628 worktree
(`build/m4.6/s4/sys-wt`) says `9974 of 9974 headers ok` [R, run there once the rule's tag was in its diagnostics.def]. No test, no Silicon, no driver
run of any kind. Per the coordinator's correction every file lives ONLY under
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s4/sys-wt` (same relative paths); the m4.6 worktree holds none of them
(`git status --short | grep -i 'sysroute\|system_route'` is empty; its `scripts/test_run_tests.py` has my class removed, 0 occurrences; its remaining
diff there is test-mutator-v2's). Generator (idempotent, ROOT = sys-wt): `build/m4.6/s4/test-mutator-sys/gen.py`. Every expected line is the
program's `#include` (computed by the generator), recorded as a `Pre-registered` line in each header; all are question-160 candidates.

## Files (all under sys-wt) and the mutant each kills (design section 4)
Headers `tests/scalar/headers/`: `sysroute_free.h` (contract + body), `sysroute_excess_init.h`, `sysroute_string_too_long.h`, `sysroute_multichar.h`,
`sysroute_register_array.h`, `sysroute_nested.h` (includes `"sysroute_nested_w.h"`), `sysroute_nested_w.h`, `sysroute_twice.h` (`typedef int sysroute_word;`,
valid to read twice, so no guard is needed and two records are certain). Route is `#include <../tests/scalar/headers/X.h>`.

| file (tests/scalar/...) | modes | expect | kills |
|---|---|---|---|
| negative/sysroute_free.c | c23, c++20 | rejected cerastes-program_file_read_as_system @ L8 | pass never refuses; pass skipped in C++ (both modes) |
| negative/sysroute_excess_init.c | c23 (c-only: C++ #146 both routes) | same @ L9 | the #1162 route hole; pass accepting a construct-bearing header |
| negative/sysroute_string_too_long.c | c23 (c-only) | same @ L9 | #1828 |
| negative/sysroute_multichar.c | c23, c++20 | same @ L8 | #1422 in both modes |
| negative/sysroute_register_array.c | c23 (c-only) | same @ L9 | #138 |
| negative/sysroute_nested.c | c23, c++20 | exactly one, @ L8 (primary's include line) | dropping `covered` (two errors); anchoring at the immediate parent (error would be in sysroute_nested.h, not the primary) |
| negative/sysroute_twice.c | c23, c++20 | two: @ L8, @ L9 | reporting only the first file / per canonical file |
| negative/sysroute_early_end.c | c23, c++20 | the one error @ L8; the program's own `cerastes_old` in a pure body (old_outside_ensures) is NOT expected | "report and go on" (annotation checks running after the new error); the pass placed after check_annotations |
| negative/sysroute_{excess_init,string_too_long,multichar,register_array,nested}_quoted.c | as their route tests | the front end's own refusal in the header: excess_initializers_ignored @ headers/sysroute_excess_init.h:L6; excess_characters_in_literal_ignored @ ..._string_too_long.h:L6; multi_char_literal @ ..._multichar.h:L6; address_of_register_variable @ ..._register_array.h:L7; multi_char_literal @ ..._nested_w.h:L6 | show each route test's header is a real front-end refusal by quotes (the claim "the route hides it"); a pass that wrongly refuses a quoted include is killed by the positives below |
| sysroute_free_quoted.c (positive) | c23, c++20, native-ok | verified | dropping the flag test (the quoted include of a program file would be refused); quoted include unflagged |
| negative/sysroute_free_quoted_pre.c | c23, c++20 | error precondition @ L13 (first call) | its error twin (the rule's refusals are `rejected`, which does not count as an error twin); the quoted header is still verified by contract |
| sysroute_twice_quoted.c (positive) | c23, c++20, native-ok | verified | a header read twice by quotes is not refused; `twin-exempt` (its only counterpart is the rejected sysroute_twice.c) |

The positives' `twin:` is named by the must-fail tests (all route tests and quoted twins name `sysroute_free_quoted.c`, except `sysroute_twice.c`,
which names `sysroute_twice_quoted.c`). Not written: dropping the library exemption and dropping the vlibc-source exemption are killed by existing tests
(every `<string.h>` test; `tests/vlibc/string_src.c`), as the design says; the symlink and `/usr/local/include` routes need a file in a system directory or a host
directory and have no test (the C route 5 "other file of <repo>/include" has none either).

## Doc example (sys-wt/doc/modules/ROOT/examples/verifying/)
`system_route_rejected.c` (c23, c++20; `rejected cerastes-program_file_read_as_system @ L10`; include `<../doc/modules/ROOT/examples/verifying/headers/system_route.h>`),
`headers/system_route.h` and an ADDITION: `system_route_fixed.c` (verified, native-ok; the same program with `"headers/system_route.h"`). Deviation: the header
cannot sit "next to" the example, because a helper header must be in a `headers/` directory (tests/README.md, Helper headers) and must be included by quotes by a test
of the area to avoid being an orphan; the fixed twin is that test and is also the page's fix. The header is construct-free on purpose so the fixed twin verifies.
The doc owner can include `tag::source[]` of both. [I] The page text is the doc owner's.

## Harness unit test
`SystemIncludeRouteTests` at the end of sys-wt's `scripts/test_run_tests.py` (before `if __name__`; `@e2e_gate(_real_verifier_available(), ...)`; compiled
with py_compile, NOT run). Cases (c23 and c++20 each): `-I<driver's own system dir that holds stddef.h>` (read from `--cerastes_print_edg_command`) with a program
`#include <stddef.h>` at line 1: exit 2, stdout empty, one `error #`, `program.c", line 1: error #cerastes-program_file_read_as_system: "...stddef.h"`; twin without `-I`:
accepted through the hook (exit 3, "Silicon did not finish within 0 seconds"); twin `-I<non-system dir>` with `<sysroute_user.h>` accepted (an angle include through a user
directory is not flagged: the route, not the brackets); the program with an own old_outside_ensures gets the new error only. [I] It relies on cerastes.h including nothing
(true: no `#include` in include/cerastes.h) and on the EDG #1819 warning not being an `error #`.

## Risks / for the run on the built binary
- Pre-registered, unrun: all lines (L6/L7 in headers are the construct lines; L8/L9 the include lines). The register-array header's #138 is expected at the subscript line
  (`return r[1];`, L7) as in tests/memory/negative/array_reject_register.c; if EDG reports at the declaration, that is a question-160 correction.
- `sysroute_twice` assumes each `#include` of an unguarded file is a record; a guarded header was avoided because EDG may skip re-reading it.
- `sysroute_early_end` copies reject_pure_body_old.c's body (old_outside_ensures there is a back-end check, in both modes).
- Doc example expects the front end to put `<../doc/...>` through `<repo>/include/..`: the same spelling as the test route.
- Processes: none left. The background `--check-headers` I started in m4.6 finished.
