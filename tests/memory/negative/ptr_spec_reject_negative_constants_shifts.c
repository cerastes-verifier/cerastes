// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_folded.c
// Pins: 0065 items 1 and 8 (audit round C-c, finding V1, probes A/e/e_r05.c and e_r35.c; the checker now refuses it (il-analyst report 17, item 2); it was accepted on the audited build): an atom's base offset that is a constant negative number written with an operator the checker's `eval_const` answers "unknown" for, `p + (-1 >> 1)` and `p + (-(1 << 3))`, VERIFIES in c23 and c++20 on the audited build (the audit's functions verified with `CERASTES_CHECK(0 == 1)` in the body); it must be rejected at its C line like the literal `p + -1` and the difference `p + (0 - 1)` (ptr_spec_reject_negative_constants_folded.c); a file of its own so that one spelling that is still accepted does not mask the other
// Pre-registered from the audit's finding V1 (round C-c), before any run in this file: rejected at each marked line. First run after the checker's fix: both rows matched, tag `unsupported_expression`, in both modes. Before: the tag (`unsupported_expression` is the tag the checker's refusal of a constant-valued negative offset prints in ptr_spec_reject_negative_constants_folded.c; `unsupported_annotation` is the other candidate) and the stage. On the audited build both functions VERIFIED in both modes (V1)
#include <cerastes.h>

int shift_right(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (-1 >> 1), n))  // <- here
{
  (void)p;
  return 0;
}

int negated_shift(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + (-(1 << 3)), n))  // <- here
{
  (void)p;
  return 0;
}
