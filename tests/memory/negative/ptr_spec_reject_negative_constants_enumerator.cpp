// expect: rejected cerastes-unsupported_expression @ L11
// mode: c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 items 1 and 8 (audit round C-c, finding V1, probe A/e/e_r17.c; the checker now refuses it (il-analyst report 17, item 2); it was accepted in c++20 on the audited build): an atom's base offset written with a C++ enumerator inside an operator, `p + (QM + 0)` with `enum E { QM = -1, QP = 1 }`, verifies in c++20 on the audited build (the audit's function verified with `CERASTES_CHECK(0 == 1)` in the body; `eval_const` calls an enumerator unknown); it must be rejected at its C line. A `.cpp` file because the audit saw the form accepted in c++20 only (the same C file is refused in c23)
// Pre-registered from the audit's finding V1 (round C-c), before any run in this file: rejected at the marked line. First run after the checker's fix: matched, tag `unsupported_expression`. On the audited build the function VERIFIED (V1)
#include <cerastes.h>

enum E { QM = -1, QP = 1 };

int enumerator_offset(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (QM + 0), n))  // <- here
{
  (void)p;
  return 0;
}
