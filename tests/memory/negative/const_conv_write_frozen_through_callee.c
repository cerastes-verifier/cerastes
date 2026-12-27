// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a callee that writes through a cast may not be given a frozen local: `owns` asks `write`
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void set_one(const int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *(int *)p = 1;
}

void f(void)
{
  const int k = 7;
  set_one(&k);  // <- here
}
