// expect: error pointer-comparison @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_arith_diff.c
// Pins: 0065 item 4: p - q of two parameters that each own their own object: pointer-comparison (two owned objects are two blocks)
// Pre-registered from record 0065 item 4, before any run
#include <cerastes.h>

long dist(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q))
{
  return p - q;  // <- here
}
