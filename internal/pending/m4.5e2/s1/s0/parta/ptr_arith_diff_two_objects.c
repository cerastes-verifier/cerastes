// expect: error pointer-comparison @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_arith_diff.c
// Pins: 0065 item 4: p - q of pointers into two arrays: pointer-comparison ("subtracts q from p, which may not point into one object")
// Pre-registered from record 0065 item 4, before any run
#include <cerastes.h>

long across(void)
{
  int a[3] = {1, 2, 3};
  int b[3] = {4, 5, 6};
  return &a[1] - &b[1];  // <- here
}
