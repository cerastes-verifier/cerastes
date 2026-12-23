# edg-backend-c report 2 (M4.7 s2, step 2: Part X, encoder). Written 04:16Z 22 Dec

## Outcome
[R] Part X's encoder is in the tree, builds, `format.sh --check` clean (140 files). With il-analyst-c's VIR half: the part-x-tests run shows only test-file problems and one slow pair (below). No process left.

## Built (`src/backend/encode.cpp`; `internal/encoding.md`, the encoder's function-pointer subsection)
- X1: `contract_only`; `call()` puts `atom_edges_` caller -> such a function, `complete_fn_types` puts them from it to every escaped function with a body.
- X2: `refuse_covered_static_without_body` replaces `refuse_owned_on_trusted_method`, calling vir.h's `static_brings_block` / `static_covers_output` / `static_can_hide_block`. The "(M8)" comment went with it.
- X3: `reads_fn_parameters` takes bodiless non-vlibc signatures; `result_vtype`; `fn_signature_type` (parameter or result, per declaration); a call's fn result is not re-typed from the IL expression.
- X3 recursion: each CALLER of a bodiless function whose signature mentions K is in `fn_callers_` for K (marked edges, message names the function). My first form put them on the bodiless function itself: there was no edge caller -> it, so all three `fnptr_ext_reject_recursion*` VERIFIED. Fixed; all three refused.
- The same missing edge left non-owning callers without the atoms (`static_local_ext_two_declared.c` failed). Fixed.
- N2: `eok_dot_static` / `eok_points_to_static` have a text.

## Decision for you
1. (B) is wider than record 0076 item 8: il-analyst-c's `static_can_hide_block` also refuses a local that brings NO block, when a bodiless method carrying it holds a block below a covered atom. I built it (check.cpp errors otherwise; fail closed), with its own message. The record needs the sentence, or both halves drop it.

## Test run (`part-x-tests`, 111 files, first mode each, serial Silicon; log `edg-backend-c/vrun.log`)
The run used the binary BEFORE the caller-edge fix. After the fix [R]: Viper of 98 of 100 emitted files is byte-identical; the 2 that differ (`static_local_ext_two_declared{,_unsequenced}`) now give their expected line (Silicon); all 10 `rejected` files give theirs (hook).
Left, for test-mutator-c (the files are theirs, untouched):
- `fnptr_ext_owning_two.c`, `static_local_ext_owning_two.c` (expect verified) and both `_dropped` twins (expect leak): get `uninitialized` at L27 / L29: `return -1` after the second `malloc` fails leaves `a` owning an unwritten block. That is the right verdict.
- `static_local_ext_set.c` (expect verified): `self_comparison` L26 (`x == x`).
- **Slow (plan 9, over 120 s):** `static_local_ext_owning_other_type.c` and `negative/..._dropped.c`: no answer in 180 s; the dropped one none in 170 s run alone. Cause not looked at (not the encoder's text as far as I know: [I]).

## Existing tests
- [R] Of the 157 tests with fnptr/function in their name: Viper against Commit 1 (`frozen/c1`): none differs; 5 newly emit, the flips: `negative/fnptr_fence_bodiless_parameter.c`, `_result.c` (both now verified with Silicon), `negative/fnptr_static_owning_{pointer,member,reached}.c` (verified: the part-x-tests positives). These 5 `expect:` lines are Part X's flips.
- [R] Their other `rejected` lines still hold.
- [R] `owning_field_cover_fresh_leak.c`: `unsupported_declaration` L20, as question 725.

## Not run
Full-suite regeneration/vprdiff, `rejections.py`, VIR self-test (check.cpp `fnptr_rej_declared_only` in selftest_cases75.inc may now be stale: il-analyst-c's), lint, `run_tests.py`, C++ mode of the part-x files (all but `.cpp` ran as C23).
