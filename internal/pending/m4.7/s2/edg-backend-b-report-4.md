# edg-backend-b report 4 (M4.7 s2): the two text defects are fixed

Written about 03:25Z 22 Dec. Build and `format.sh --check` clean (140 files).

- [R] **Member calls**: `fn_operator_refused` now lets `eok_dot_member_call`, `eok_points_to_member_call`,
  `eok_dot_pm_call`, `eok_points_to_pm_call` through. **One more case of the same kind**: `x.f` / `p->f` with `f` a static
  member function (`eok_dot_static` / `eok_points_to_static` with an `enk_routine` second operand, `il_def.h:14213`):
  `s.sm(1)` read "an operator on a function pointer"; it reads the old "a call that does not name a function" again
  (`call()` does not take it for a call through a pointer). No other operator found: the rest of the operand-pointer
  cases are the program's own operators on a value.
- [R] **Lemma parameters** (`K *` and `K **`): "... (a function pointer in a `pure` function, a predicate, a getter, a
  lemma or ghost code: M8, record 0076)", tag and line kept. `pure`, predicate, getter, ghost-local and lemma-local
  contexts already print their own tag with M8 (or no milestone); unchanged.
- [R] Texts against a1 and base, only the affected files, by the hook (`edg-backend-b/rej-after`, `cmp_after.py`):
  `reject_pure_member_function.cpp` is the base's text again; `lemma_reject_function_pointer_parameter.c` (2 runs) has
  the new text; every `fnptr_*` and `forall_reject_form_pointer_global.c` run is as in a1.
- [R] "Not built, Values" contexts still naming M4.7 (not changed): a counted block `int (**t)(int) = calloc(...)` says
  "M4.7, not built yet" (its `K **` local is Part C; the block itself is M8); a global `(int*)inc` says "the address of a
  function (M4.7)" (`encode.cpp:17079`, an older text for a conversion, M8; printed by the new tests
  `fnptr_reject_object_pointer_{global,static_local}.c`). No other context printed "not built yet" in the probes
  (`edg-backend-b/m8/`).
- [R] Seen, not looked at: a `decreases` over a function pointer prints its one report twice.

The proofs of report 3 were run on a1; these edits change diagnostics only, so no Viper changes [I, not re-run].
