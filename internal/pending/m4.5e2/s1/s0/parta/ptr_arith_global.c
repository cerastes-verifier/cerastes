// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: g + i on a global array in code (the program of the retired row of global_array_reject_expressions.c L37) with one past the end allowed, and *(g + 2) under owns(g)
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int *plus(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
{
  return g + i;
}

int third(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == g[2])
{
  return *(g + 2);
}
