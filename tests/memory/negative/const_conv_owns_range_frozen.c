// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `owns_range` over a pointer to `const` is not lent a frozen array
// Pre-registered from record 0078 items 2, 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void set_first(const int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0] == 4)
{
  ((int *)a)[0] = 4;
}

void f(void)
{
  const int a[2] = {1, 2};
  set_first(a);  // <- here
}
