# test-mutator-d, report 1 (S15 session 1): Part C's tests and flips ready; Commit 1 pins in the tree

W = the worktree, S = W/build/s15/s1, C = S/test-mutator/C.

## Outcome
Every listed flip of the plan and question 1522 measures EXACTLY as listed, and all of Part C's new tests pass: **329 passed, 0 failed** over 116 files (every
mode, native-ok 54 + 54) [R: `C/final.log`, 18:36 to 18:39Z, Part C build copied to `C/bin`, sha256 f1cc73ef..]. That tree is a scratch copy (`C/treeflip`) with
the harness patch below. **Nothing of Part C is in W/tests or W/doc.** No existing `expect:` line was changed. No unsound finding; no wrong program verified.

## Decision needed (blocks two of the approved outcomes)
The harness cannot express question 1522's two warning-carrying outcomes [R: `--check-headers` on the flipped tree]:
1. `frontend-warning bad_return_value_type` is not in `VERIFY_WARNING_TAGS`, so `fnptr_kconst_reject_drop_const_return_member.c` (errors + its warning) and the
   `verified` pin of `drop_const_return.c` are header errors.
2. A positive test under `tests/memory/` must be `native-ok`; the `drop_const_return` program cannot be (`-Werror`).
`C/harness/harness.patch` (`git apply --check` passes): the tag joins the list; a `c-only` `verified` test that lists it is exempt from `native-ok`
(`NATIVE_REFUSED_WARNING_TAGS`); a self-test for the exemption and the updated list assertion; two README sentences.  `NativePolicyTests` (10) and
`EvaluateVerifyTests` (56) pass on the patched copy; `test_run_tests.py` whole NOT run.  `run_tests.py` is not a file of mine: your word, and a line at decision
0025 item 4 is yours.  Recommended: apply it with Commit 2 (the alternative, leaving the two pins refused, contradicts 1522 (a)).

## To apply Part C (on your word, after the merge of s14)
1. `git apply C/harness/harness.patch`; 2. `python3 C/partc_flips.py` (dry: names the source line of every new expect; run on W today: 56 writes, 16 removals) then
`--apply`; 3. copy `C/tests/memory/const_conv_*` (12), `C/tests/memory/negative/const_conv_*` (46) and `C/doc/modules/ROOT/examples/memory/const_find{,_error}.c`.
Every edit of the script asserts the old text, so a file the merge changed aborts it before any write.
- The sixteen pins that verify are `tests/memory/const_conv_*` (names in the script), each with a `_wrong` twin.
- Program changes beyond the header: the four corrections of 1522 (4); stale `// <- here` markers moved or removed; two blank lines of `..._return_member.c`
  and a pre-registration comment of `ptr_spec_reject_diff_qualifiers.c` given up so the listed line numbers stand; one comment of `range_cpp_forms.cpp`.

## For the page
`const_find.c` and `const_find_error.c` (27 tagged lines each). Console text of the second [R, both modes]:
`const_find_error.c:30: error: permission: writes `*p` without owning it: the object it points to may have ended, or `p` may be one past the end of its object`
It does not say the array is `const` (the root of a store through a pointer is not known, record item 13): the page's prose has to.

## Drafts corrected (new files only) [R: `C/run1.log`, `C/flips*.log`]
- `owning_field_leak`: the leak is at the closing brace (L21), not at `free`. Three array twins warned #550 in C: each now reads the array.
- `reject_{volatile,atomic,restrict}.c` were refused at the parameter's type, never reaching a conversion: rewritten as casts that take `const` off and put the
  qualifier on (atomic, restrict `c-only`).
- Added: `compare_ne_wrong.c`, `compare_cast_wrong.c`, `r == (int *)p` in `compare.c`.
- `free_frozen.c` and `owns_block_frozen.c` fail the same way without `const` (a local has no token) [R: `C/ctl/`]: they pin the lifted refusal only. Every other
  write or lend twin over a local verifies with only the `const` taken off.

## Seen, not Part C's
A written identity cast `(unop *)t` on a MUTABLE local array of function pointers is `rejected unsupported_expression` on the base too (fail closed) [R].

## Coverage, point 5, Commit 1
- `C/coverage.md`: each bullet of item 3, its positive and twin; one write twin per kind of frozen local.
- Point 5: `W/scripts/viper_mutate.py` + its test are MODIFIED (not part of Commit 1 unless wanted): classes `freeze-dropped`, `-doubled`, `-moved`,
  `-exit-write`, read from the text (`freeze_shapes`: the scalar `exhale acc(P.v_T, write / 2) && acc(P.d_T, write / 2)`, the `fz_arr_*` call, exit asserts of a
  place frozen in the same method; none behind a `goto`). Whole self-test OK; smoke run on three Commit 1 tests: 28 mutants, 0 invalid, the positives kill all,
  5 survivors all on the one `check` twin whose path stops before the row [R: `C/msmoke.sh`]. The full run after Commit 2: not run.
- Commit 1 pins and finding 5: `S/test-mutator-d-pins.md` (in W/tests, `expect:` lines L25, L25; frozen/l4).

## Not run
`run_contracts.py`, the Viper lint, the whole `run_selftests.py`. No counsel call. No process of mine is left. I am probably past 300k tokens [I]:
give the next part to a fresh agent from `S/test-mutator-d-state.md`.
