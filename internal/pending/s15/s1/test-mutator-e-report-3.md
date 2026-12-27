# test-mutator-e, report 3 (S15 session 1): harness suite, viper_mutate, Audit C's and Audit C2's tests

W = the worktree, S = W/build/s15/s1, E = S/test-mutator-e. Nothing staged or committed by me.

## Harness self-test and viper_mutate
- [R] `python3 scripts/test_run_tests.py` whole, `CERASTES_REQUIRE_E2E=1`, under the build lock: **Ran 1488 tests, OK (skipped=1)**, 733 s (`E/suite.log`). The skip is `ErrorMessagesPageTests.test_the_real_tree_is_inactive_until_the_page_exists` (the page exists). `build/cerastes` is unchanged after it (091d50e9).
- [R] `viper_mutate.patch` applied to W (`scripts/viper_mutate.py`, `test_viper_mutate.py`); `test_viper_mutate.py` whole with `CERASTES_REQUIRE_E2E=1`: **108 tests, OK** (`E/vmt.log`). The mutation lane: not started (waits for Commit 2).
- [R] Static stages on W (`E/static.log`, before the C2 files): `--check-headers`, `check_doc_examples.py`, `check_parts.py verify`, `mutate.py --validate`, `check_paths.py`, `format.sh --check`, all green. Header check after the last file: 14257 of 14257.

## Audit C2, S2 (the byte-range guard): both REFUSED
[R] `tests/vlibc/negative/string_src_memcpy_second_cast.c` (L15) and `string_src_memcpy_cast_store.c` (L23): `rejected cerastes-unsupported_expression`, "a conversion to or from a pointer type", c23, `vlibc_source_fixture` (`E/run6.log`), at the pre-registered lines and tag.

## Audit C2, S1: four pairs in tests/memory{,/negative}
[R] 36 passed, 0 failed, both modes, native-ok clang 8 and GCC 8 (`E/run8.log`).

| positive | twin, outcome | the one change |
|---|---|---|
| const_conv_pure_arg.c | _false: check L19 | 5 to 6 |
| const_conv_forall_arg.c | _false: postcondition L23 | bound 3 to 2 |
| const_conv_predicate_arg.c | _false: postcondition L36 | the precondition's `count == 0` dropped |
| const_conv_lemma_arg.c | _false: postcondition L20 | `== *p` to `== 0` |

- **A lemma has a positive** (your question): it claims `get((int *)p) == *p` through the cast.
- The getter's positive is mine: it requires and keeps a count of 0, and the twin is probe `d02` (`cerastes_old` takes no getter call: error #158).
- **Expect lines corrected after the first run, in my own new files:** the three postcondition twins first named the `ensures` line; a failed postcondition is reported at the function's exit. Each header says so.

## The lint over all new and flipped tests (243 texts, no Silicon)
[R] Committed lint c1ec70e7: 28 problems, all RO5, the eight known must-fail tests; nothing else (`E/lintall4.head.log`). The working lint of lint-owner-c (b6e1a787): 243 files clean.

## Audit C (report 2): 13 files, 50 passed
Unchanged since: `test-mutator-e-report-2.md`. One point from it: the offset range is `(p + 1, n)`, since the lint does not read the count `n - 1`, with or without `const`.

## A blocked command
A removal loop over my own drafts (`rm -- "$W/$f"`) was refused by the rm safety check; I did not re-issue it, and overwrote the eight files in place with the generator instead. Two earlier loops of the same form, on my own uncommitted drafts, had run (13 files, then 13 again), each file written anew by its generator right after.

No counsel call.
