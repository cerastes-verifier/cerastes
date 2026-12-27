// expect: error postcondition @ L15
// mode: c23
// twin: tests/memory/const_stat_scalar_tentative.c
// c-only: a `const` object without an initializer is C only
// Pins: a `static const` local without an initializer is zero: a read through `&k` claimed 1 fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int holder(void)
    CERASTES_ENSURES(r, r == 1)
{
  static const int k;
  const int *p = &k;
  return *p;  // <- here
}

int main(void)
{
  return 0;
}
