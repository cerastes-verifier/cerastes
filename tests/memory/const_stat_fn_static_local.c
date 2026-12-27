// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 4 (S15, question 1526; was `negative/fnptr_cell_reject_const_static_local.c`, 0076 Not built): a `static const` function-pointer local is a read-only block of its function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  static int (*const p)(int) = inc;
  return p(1);
}
