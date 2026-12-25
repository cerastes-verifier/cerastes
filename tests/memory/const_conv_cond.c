// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: the arms of a `?:` differ by `const`, in code and in a contract (the composite type converts one arm)
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

const int *pick(int c, int *a, const int *b)
    CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b))
    CERASTES_ENSURES(r, cerastes_live(a) && cerastes_live(b) && r == (c != 0 ? a : b))
{
  return c != 0 ? a : b;
}

void use(int c)
{
  int x = 1;
  const int y = 2;
  int *p = (int *)pick(c, &x, &y);
  CERASTES_CHECK(*p == (c != 0 ? 1 : 2));
  (void)p;
}
