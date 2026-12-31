#include <cerastes.h>
struct S { int x; };
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 1; }
int f(void) CERASTES_ENSURES(r, r == 5)
{
  int a[3] = {5, 5, 5};
  struct S s = {5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { set(&s.x); i += 1; }
  return a[1];
}
