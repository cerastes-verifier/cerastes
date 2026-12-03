// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: a + 1 and a + i passed to a callee that owns the one element (set(&a[i])'s analogue): the callee's atom lends the cell, the caller reads it back
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

int fixed(void)
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  set(a + 1);
  return a[1];
}

int symbolic(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  set(a + i);
  return a[i];
}
