// expect: error pointer-comparison @ L13
// expect: error pointer-comparison @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_arith_diff.c
// Pins: 0065 item 4: p - q of pointers into two arrays: pointer-comparison ("subtracts q from p, which may not point into one object"), for pointers into two arrays and for two parameters that each own their own object (two owned objects are two blocks)
// Pre-registered from record 0065 item 4, before any run
#include <cerastes.h>

long across(void)
{
  int a[3] = {1, 2, 3};
  int b[3] = {4, 5, 6};
  return &a[1] - &b[1];  // <- here
}

long dist(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*q))
{
  return p - q;  // <- here
}
