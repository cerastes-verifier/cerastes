// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_static_local.c
// Pins: the value row of a `static const` local's block: a read through `&k` is 12, not 13
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int through(void)
    CERASTES_ENSURES(r, r == 13)
{
  static const int k = 12;
  const int *p = &k;
  return *p;  // <- here
}

int main(void)
{
  return 0;
}
