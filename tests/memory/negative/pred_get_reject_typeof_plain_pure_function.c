// expect: rejected cerastes-spec_call_in_code @ L19
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit B, S1): the same local over a plain `pure` function that is no getter (`__typeof__(twice(k))`) named in a `check`: C1's excusal is for the macro's own copy under an attribute's argument, for any specification function
// Pre-registered from record 0069 item 11 and audit B (probe c1d), before any run; rejected: `spec_call_in_code` at the declaration (red until the edg-backend narrows C1)
#include <cerastes.h>
#include <stdlib.h>


CERASTES_PURE int twice(int a)
    CERASTES_REQUIRES(a < 100 && a > -100)
{
  return a + a;
}

int f(int k)
    CERASTES_REQUIRES(k == 1)
{
  __typeof__(twice(k)) v = 0;  // <- here
  CERASTES_CHECK(v == 0);
  return v;
}
