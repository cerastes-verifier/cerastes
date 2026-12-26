# test-mutator-e, report 2 (S15 session 1): Audit C's tests, the whole harness self-test, viper_mutate

W = the worktree, S = W/build/s15/s1, E = S/test-mutator-e. Nothing staged or committed by me.

## Audit C's S1 and N5 (13 new files, all in W/tests/memory{,/negative})
[R] 50 passed, 0 failed, both modes, native-ok clang 10 and GCC 10 (`E/run5.log`, binary rebuilt under the lock, sha256 091d50e9..). Header check 14247/14247.

| positive (tests/memory/) | twins (tests/memory/negative/), outcome |
|---|---|
| const_conv_owns_block_loop.c | _frozen (permission L14), _static (permission L15) |
| const_conv_owns_element.c | _frozen (permission L20) |
| const_conv_owns_range_offset.c | _frozen (permission L20), _static (rejected cerastes-unsupported_expression L21) |
| const_conv_owning_n_param.c | _frozen (permission L15), _static (rejected cerastes-unsupported_expression L16) |
| const_conv_sums_dead_branch.c | const_conv_sums_live_branch.c (permission L16) |

- [R] Each twin prints exactly one error (`E/msg.log`). The frozen ones differ from their positive by `const` on the array and the marker.
- **Change from the instruction:** the offset range is `cerastes_owns_range(p + 1, n)` over `int a[4]`, not `(p + 1, n - 1)`. The lint does not read the count `n - 1` (record 0065 item 8), with or without `const`: an `int *` program of the same shape verifies and lints 3 problems (`E/lintctl/`). `(p + 1, n)` is the removed pin's own form (`ptr_spec_reject_range_forms.c` L111) and lints clean.
- **The block-atom twins** fail because a local or a static array is no allocation, and fail the same way without `const` [R: `E/ctl2/`, the frozen one made mutable]. They pin that the atom is read in an invariant, not a `const` refusal.
- Draft fault fixed before these results: a missing `(void)n;` in the range callee (native-ok).

## The lint over Part C's tests (known to you: edg-backend-f, ruled 21:01Z, lint-owner-c)
[R] `regen_vpr.py` over all 131 new and flipped files (227 texts, no Silicon), committed lint c1ec70e7: 28 problems, all RO5, in 8 must-fail tests; nothing else (`E/lintall3.log`). The same eight as edg-backend-f's `lint2`.

## Harness self-test and viper_mutate
SUITE_RESULT
- [R] `viper_mutate.patch` applied to W (`scripts/viper_mutate.py`, `test_viper_mutate.py`, 224 insertions, 8 deletions); `test_viper_mutate.py` whole with `CERASTES_REQUIRE_E2E=1`: **108 tests, OK** (`E/vmt.log`). The mutation lane: not started (waits for Commit 2).
- [R] Static stages of check.sh on W (`E/static.log`), all green: `--check-headers`, `check_doc_examples.py` (0 problems), `check_parts.py verify`, `mutate.py --validate`, `check_paths.py`, `format.sh --check`.
  Not run: shellcheck, py_compile, `vlibc_contracts.py`, the EDG checks, `run_selftests.py` over the other suites.

No counsel call.
