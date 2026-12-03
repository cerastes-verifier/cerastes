// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: p + 1 on a parameter that owns a range of two: not null (a positive count), live, in bounds (the control of negative/ptr_arith_add_null.c)
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

int *shift(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  return p + 1;
}
