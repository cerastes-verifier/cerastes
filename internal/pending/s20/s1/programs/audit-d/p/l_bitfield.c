// right
#include <cerastes.h>

struct R { int a : 4; int b : 4; };
int tail(void)
{
  struct R v[3] = {{1, 1}, {1, 1}, {1, 1}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].a = 2; i++; }
  CERASTES_CHECK(v[0].a == 1);
  return 0;
}
