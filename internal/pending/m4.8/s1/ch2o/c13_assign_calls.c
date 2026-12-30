// CH2O, p.33 (2.5.9): defined, nondeterministic: x is 3 or 4
#include <cerastes.h>
#include <stdlib.h>

int assign(int *p, int y)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == y && r == y)
{
  return *p = y;
}

int main(void)
{
  int x = 0;
  int s = assign(&x, 3) + assign(&x, 4);
  CERASTES_CHECK(s == 7);
  CERASTES_CHECK(x == 3 || x == 4);
  return 0;
}
