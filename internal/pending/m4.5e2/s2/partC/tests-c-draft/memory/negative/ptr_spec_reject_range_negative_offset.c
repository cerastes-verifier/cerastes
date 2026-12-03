// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 item 8 (OPEN, edg-backend report 5 Q7): a CONSTANT negative offset (`&p[-1]`) is below the pointer like `p - k`; the encoder builds it and the lowering's `0 <= k` shape line would be the only check, today the final "no lowering yet" refusal stops it
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes k01, k02; the draft row is the refusal at the C line) UNSURE: DEPENDS ON Q7: if the encoder refuses a constant k < 0 at its C line the row is as written (the tag may be unsupported_annotation or unsupported_expression: the first run decides under question 160); if the lowering owns it, the row is a verification error at the call-free clause and this file changes
#include <cerastes.h>

int f(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(&p[-1], n))  // <- here
{
  (void)p;
  return 0;
}
