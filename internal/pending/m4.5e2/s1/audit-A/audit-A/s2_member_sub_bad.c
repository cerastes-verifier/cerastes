#include <cerastes.h>
struct S { int x; int b[3]; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct S s = {1, {2, 3, 4}, 5};
  int *e = s.b + 3;
  int *q = e - 2;
  return *q;
}
