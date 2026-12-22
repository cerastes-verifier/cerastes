# il-analyst-e report 1: an enumeration and its integer type in rule (C) (M4.7 session 2)

**Outcome: built, checked, ready for Commit 2. No test's verdict or Viper changes. One choice beyond the record's sentence (decide before the commit) and one related form left open, not built.** 2026-12-22, about 07:50Z to 08:02Z. No process of mine is running.

## What changed [R]
- `src/vir/vir.cpp`: new `same_for_output` ((C)'s type test only: `==`, or two integer types of one width, at least one an enumeration, through pointers and array elements); `has_sub_object` uses it (so `array_holds` does too); new `has_enum_twin`; `static_unclear_output` never counts an output as listed when the local has a sub-object matched only that way (without this, a struct with an `int` leaf beside an `enum` leaf would still count as listed through `Cover::Leaf`). `Type::==`, `implicit_cover`, `cover_leaf`, `static_handed_out`, (A), (B): untouched.
- `src/vir/vir.h`: the comment on `static_unclear_output`.
- `src/vir/check.cpp`: no edit; `bodiless_statics` already goes through `static_refused_on`.
- `src/viper/selftest_cases75.inc`: helpers `sel_color`, `sel_enum_output`; rejections `fnptr_rej_decl_unclear_enum_{direct,load,depth,output,enum,leaf}`; acceptance `fnptr_decl_enum_not_handed`.
- sha256: vir.cpp d64fa993..., vir.h 10f75000..., selftest_cases75.inc 2cf7935d..., check.cpp e575959c... (unchanged by me).

## For you to decide: two enumerations
The record and briefing say "an enumeration and an integer type". I also refuse **two different enumerations** of one width (`static enum color c` beside `enum shade* get()` with `owns(*r)`): a function defined elsewhere does `unsigned* p = where(); return p;` from `enum shade* get(void)`, two conversions without a cast.
- [R] `gcc -std=c23 -Wall -Wextra -Werror` accepts it and the program aborts (`il-analyst-e/native/r3_other.c`, `r3_use.c`: `Assertion '*a == LIGHT' failed`).
- [R] `frozen/x3/cerastes verify il-analyst-e/p/r3_two_enums.c --std=c23`: `verified (2 functions; ...)`. So the narrow rule leaves a wrong program verified.
- Recommendation: keep it (fail closed, refusal-only) and make the sentence in (C): "reads two integer types of one width as one type when at least one is an enumeration". To go back to the narrow rule: replace `(a.int_type->is_enum || b.int_type->is_enum)` with `!=` of the two and drop `..._enum_enum`.

## Left open, not built: `int` and `unsigned` without an enumeration
- [R] `il-analyst-e/p/s1_signedness.c` (`static int n` handed out; declared-only `unsigned* get()` with `owns(*r)`) is **verified** by the new build (`--std=c23`). With `return (unsigned*)where();` in the other unit it builds under `-Werror` and aborts (`Assertion '*a == 1' failed`).
- It needs an explicit cast in the other unit, so it is not the record's "without a cast" case; C 6.5p7 lets corresponding signed and unsigned types alias [I], so that unit is defined C. [I, not probed] the same holds for a `char` or `unsigned char` output, which may alias any object.
- My recommendation: add it to session 3's audit list beside the two untagged structures, with a sentence in Consequences; the fail-closed fix is one more clause in `same_for_output` (int of one width, any signedness).

## Also for Part C
[I] C takes `enum color (*)(void)` and `int (*)(void)` as compatible. VIR's function types compare by identity, and the type test does not look into them. No effect now (a `static` function pointer and a pointer to one are refused); Part C must extend the test when it accepts them.

## Checks [R]
- `audit-x3/p/q09_enum_fixed_this_unit.c`, `q10_enum_fixed_direct.c`, `q09u_enum_plain_this_unit.c`, by the hook, `--std=c++20` and `--std=c23`: new build `unsupported_declaration` (rc 2) in all 6; `frozen/x3` accepts all 6 (rc 3, the hook's timeout). `--std=c17` is not a mode of `verify`.
- Own probes, same way, new refuses / x3 accepts: `r1_enum_leaf.c`, `r2_int_local_enum_output.c`, `r3_two_enums.c`, `r4_depth_pointer_local.c` (in `il-analyst-e/p/`). `r5_not_handed_out.c`: verified by the new build. `r1` is also `verified` by x3 and aborts natively.
- VIR self-test on the final binary: 4858 lowering cases, 1480 rejection cases, 0 problems. `$S/base/st` (9,604 files) and `$S/x3/st` (9,714): 0 missing, 0 differ.
- Negative control: with the new clause returning false, all 6 new rejection cases FAIL ("got 0"); source restored (same sha256), rebuilt, self-test 0 problems.
- `fnptr_decl_enum_not_handed.vpr`: Silicon "finished verification successfully"; `lint_viper`: 1 file clean.
- `format.sh --check`: 140 files conform.
- Regenerated Viper, 206 files of `static_local_ext_*`, `fnptr_ext_*` (both directories) and `static_local_*` doc examples, both modes: **360 expected, 360 written, 0 missing: the rule refuses none of them.** Same sources through `frozen/x3` and the new build: 360 identical, 0 differences.
- Against `$S/x3/vpr`: 330 in both, 314 identical, 16 differ, 30 new. All 16 are in the 8 test files edited since x3 (`address_arg_array`, `_element`, `_member_element`, `_array_internal`, `leaf_kinds`, `leaf_kinds_checked`, `other_outputs_not_handed_out` and `_checked`). `leaf_kinds` needs no further split: `leaf_kinds_enum(_checked)` exist and are still written.
- A grep of the other tests with an `enum` and a `static` local found none. The whole suite was not regenerated.

## Not run
`run_tests.py`; the full lint of the self-test directory; a test file under `tests/` for the refusal (not mine to write: the advisor asked for `rejected unsupported_declaration` tests for `q10`, `q09` and the enum-leaf struct, so test-mutator needs them; `il-analyst-e/p/r1`, `r3` and the audit's q09, q10 are ready sources).
