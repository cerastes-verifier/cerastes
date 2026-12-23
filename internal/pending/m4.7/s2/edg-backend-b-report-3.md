# edg-backend-b report 3 (M4.7 s2): the proofs of snapshot a1 (66a6db66)  all done

All run from `$S/audit-a-wt` with `$S/frozen/a1/` (checksums match its SHA256SUMS), script `a1/proofs.sh`, at most 2
verifier runs at a time.

## One thing to fix before the commit
[R] `tests/memory/negative/reject_pure_member_function.cpp` L19: same tag and line, **wrong text**. It said "a member
function call is not supported"; it now says "an operator on a function pointer other than ... is not supported".
Cause: `fn_operator_refused` (`src/backend/encode.cpp`) tests every operand's type, a member call's callee operand is a
pointer to a routine, and `eok_dot_member_call` is not in its list. [I] Fix: add `eok_dot_member_call`,
`eok_points_to_member_call`, `eok_dot_pm_call`, `eok_points_to_pm_call` to the list, so that the operator switch refuses
them with the old text; all four stay refused. Not changed (you asked me to leave `src/` alone).

## Results
1. **Regeneration** [R] (`a1/logs/regen.log`, `a1/vpr`): 12939 expected, 12939 written, 0 missing. Against `base/vpr`
   (`scripts/vprdiff.py`, `.vpr` and `.map`): 12696 in both, **all identical**; **none gone**; 243 only new: 239
   `fnptr_*` (`tests/memory`, `tests/memory/negative`) and 4 `function_type_{error,fixed}.c` doc examples. Neither Flip
   had Viper in the base or has now.
2. **VIR self-test** [R] (`a1/st`): 4826 lowering cases, 1459 rejections, 0 problems. Against `base/st`: 48 new files
   (24 `fnptr_*` cases, `.vpr` and map), nothing differs, nothing gone.
3. **`rejections.py --base`** [R] (`a1/rejections.txt`, rc 1 because it differs): 4847 runs, no header mismatch.
   - `range_reject_function_pointer.c` (c23, c++20): `unsupported_type` L9 to `unsupported_annotation` L10 (Flip: the
     parameter is accepted now, the range atom is refused);
   - `reject_function_pointer.c` (c23, c++20): removed (Flip: the file is deleted);
   - 118 added lines, all `fnptr_*`. Nothing else.
4. **`rejtexts.py`** [R] (`a1/rej-out`, diff `a1/rejtexts.diff`, base paths mapped): 4731 to 4847 runs; 2 gone (the
   deleted Flip), 118 new, **9 changed**:
   | Test (runs) | Change | Reason |
   |---|---|---|
   | `lemma_reject_function_pointer_parameter.c` (2), L10 | "a pointer to a type other than ..." to "a function pointer where this version takes none ... M4.7, not built yet" | the shared function-pointer text; [I] "not built yet" is doubtful for a lemma's parameter |
   | `forall_reject_form_pointer_global.c` (2), L17 | the same | the same (a global: right) |
   | `range_reject_function_pointer.c` (2) | the Flip's new line, tag and text | as above |
   | `reject_not_invalidating_typedef_used.c` (2), L10 | "... (a marker or `owning` on a function type, once a pointer to the type is used (M8, record 0076))" | the new reader names the form |
   | `reject_pure_member_function.cpp` (c++20), L19 | **wrong text** | the finding above |
5. **Walker goldens**: not run. No source of the walker changed between `fa759b07` and the snapshot (`git diff`: under
   `src/backend` only `encode.cpp` and `diagnostics.def`; no CMake change), and the walker reads neither.
6. `scripts/format.sh --check` on the snapshot: 140 files conform.
7. **Corpus lint** [R] (`a1/logs/vpr-lint.log`): `lint_viper: 12939 files clean` (base: 12696 clean), rc 0, 2149 s.

Not run: `lint_viper.py` over the self-test outputs (not asked; the baseline has one, `st-lint`), `run_tests.py`,
`check.sh`, the box. No process of mine is left.
