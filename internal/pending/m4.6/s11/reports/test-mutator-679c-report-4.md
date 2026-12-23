# test-mutator-679c report 4 (M4.6 session 11): the full check's lint stage fixed

## Outcome
**Every command passes.** Nothing staged or committed; the four moves are plain `mv`, for you to stage.

## Changes
Moved `tests/scalar/` -> `tests/annotations/`, content byte-identical to HEAD [R, `git show HEAD:... | cmp`]:
- source_macro_for_name_outside_ascii.c
- source_names_outside_ascii.c
- source_raw_string_after_string.cpp
- source_raw_string_holding_splice.cpp

Their `twin:` lines in 16 files under `tests/scalar/negative/` point to the new paths; that is the only change in those files
[R, `git diff`]. No other reference in tests/, doc/, scripts/ or tests/README.md [R, grep]. `internal/pending/m4.6/s11/`
still names the old paths (not mine to edit).

`tests/scalar/source_percent_operator.c` stays. Cause: the braces of `f` were the digraphs `<%` `%>`, which mutate.py's
lexer reads as `<` `%` and `%` `>`, so it found no function body. Now `#define BEGIN <%` and `#define END %>`, used inside a
`{ }` body; the header says so (Pins line and one added comment line). `expect:`, `mode:`, `twin-exempt:` unchanged. [I, from
pp_scan.cpp:2180-2189] The point is kept and slightly stronger: the `<%` exemption of rule (6) is now exercised (a
`<%` that ends a `#define` list); a `<%` at the end of a code line, as before, is accepted without it.

## Commands (build/cerastes and cerastes-fe are byte-equal to frozen/c3e [R, cmp])
| command | result |
|---|---|
| mutate.py --validate | rc 0, 412 tests, 13193 mutants, 0 problems |
| check_parts.py verify | rc 0, 11161 test files, 39 long, a partition for N 1..9 |
| run_tests.py --check-headers | 11161 of 11161, 0 orphan goldens, 1 skipped |
| check_doc_examples.py | OK, 527 examples, 0 problems |
| test_run_tests.py | 1462 tests OK (skipped 1), 747 s |
| test_walker_oracle.py | 79 OK (1 expected failure) |
| test_mutate.py | 299 OK |
| test_check_parts.py | 50 OK |
| test_check_paths.py | 33 OK |
| run_tests.py on the 21 moved or changed tests, -j 8 | 51 passed, 0 failed, native-ok clang 8, GCC 8 |

Also run, the rest of what check.sh does before its tests (not asked): test_lint_viper 2551 OK (1062 s), test_viper_tokens
121 OK (1 skipped), test_lint_mutate 103, test_lintcmp 13, test_viper_mutate 72, test_vlibc_contracts 190,
test_object_identity 45, all OK; format.sh --check, check_paths.py, `bash -n`, shellcheck, vlibc_contracts.py check,
edg_tree.py and vlibc_tree.py check, check_edg_config.sh, check_edg_options.sh, check_vlibc_headers.sh: all rc 0.
Self-tests ran with CERASTES_REQUIRE_E2E=1 and CERASTES_JOBS=8. Logs: test-mutator-679c/chk-*.log, run_moved.log.

## Not run
check.sh itself, its build step (bootstrap.sh --build-only), and the stages from "tests" on (tests, viper lint, vir
self-test, token table, walker oracle, docs).

No process of mine is left.
