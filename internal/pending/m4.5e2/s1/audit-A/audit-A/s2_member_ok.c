#include <cerastes.h>
struct S { int x; int b[3]; int y; };
int f(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct S s = {1, {2, 3, 4}, 5};
  *(s.b + 1) = 7;
  return s.b[1];
}
