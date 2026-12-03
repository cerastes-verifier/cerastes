// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_arith_deref_forms.c
// Pins: 0065 item 3: *(p + n) under owns_range(p, n) is p[n]: out-of-bounds at the access (the bound row of record 0059 item 4, ahead of the permission row)
// Pre-registered from record 0065 item 3, before any run
#include <cerastes.h>

int past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return *(p + n);  // <- here
}
