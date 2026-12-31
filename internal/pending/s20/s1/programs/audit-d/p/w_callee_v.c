// right
#include <cerastes.h>
struct P { int x; int y; };

void f(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 9)
{ *p = 9; }
int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { v[i].x = 7; f(&v[0].x); f(&v[0].y); i++; }
  return 0;
}
