// expect: error pointer-comparison @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_arith_order.c
// Pins: 0065 item 5: &a[0] < &b[0] across two arrays: pointer-comparison ("compares p and q for order, which may not point into one object")
// Pre-registered from record 0065 item 5, before any run
#include <cerastes.h>

int across(void)
{
  int a[3] = {1, 2, 3};
  int b[3] = {4, 5, 6};
  return &a[0] < &b[0];  // <- here
}
