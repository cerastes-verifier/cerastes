# il-analyst-b report 2 (M4.7 s2): Audit A's F1, fix (a) (03:10Z 22 Dec)

## Outcome
[R] F1 is fixed. A `static` local array of an escaped function in a unit with a function type is no longer refused, and an element read after a call through a pointer is unknown (the `check` fails; the twin without it verifies).
[R] `lower.cpp` needed nothing: the range atom on the bodiless method emits the quantified range rows and verifies. The lint accepts the range form on `fnptr_ext`: no change asked of lint-owner-b.

## What changed (mine only)
- `src/vir/check.cpp`, `implicit_atom_of`: accepts exactly `Builder::global_atom`'s two shapes. A scalar or structure `static` local: `Owns` with no count. An array one: `OwnsRange` whose count is the `Const` of the array's element count. Both: `implicit_atom`, `GlobalAddr` of a `static` local, no offset, no args, not a string or vlibc atom. Node-for-node equality, the set rule and the read-only refusal are unchanged and hold for it.
- `src/viper/selftest_cases75.inc`: helper `sel_static_array`; `sel_escaped` takes an array flag.
  - lowering: `fnptr_ext_escaped_static_array` (fails `check`), `fnptr_ext_static_array_not_escaped` (verifies);
  - rejections: `fnptr_rej_implicit_array_missing_on_ext`, `_extra_on_ext`, `_twice`, `_wrong_count`.

## Proofs
- [R] build (all targets): no error or warning line. `format.sh --check`: conforms (this time I ran clang-format on my two files only).
- [R] VIR self-test: rc 0, 4828 lowering cases, 1463 rejections, 0 problems; against `$S/base/st` only new `fnptr_*` files differ.
- [R] Silicon on the two new lowering cases: each as expected.
- [R] lint (CERASTES_JOBS=1): 26 files clean on the self-test `fnptr_*`; 14 files clean on the emitted Viper of the seven C programs below, c23 and c++20.
- [R] real `cerastes verify`, c23 and c++20, 14 runs (`il-analyst-b/e2e/f1/*.real`): `fnptr_static_array_after_call.c` fails at `check` line 5 (exit 1); the other six verify (exit 0).

## For the test-mutator: `$S/il-analyst-b/for-tests/` (no `expect:` headers yet)
- `fnptr_static_array_after_call.c` (error: check, line 5) and `_twin.c` (verified): the audit's t07.
- `fnptr_static_array_unused.c` (f1_min), `fnptr_static_char_array.c` (string initializer), `fnptr_static_struct_array.c`, `fnptr_static_array_implementer.c`, `fnptr_static_2d_array.c` (new, `static int a[2][3]`): all verified.

No process of mine is left.
