// right
#include <cerastes.h>

union U { int a; int b; };
struct R { union U u; int k; };
int tail(void)
{
  struct R v[3] = {{{1}, 1}, {{1}, 1}, {{1}, 1}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].u.a = 2; v[0].u.b = 3; i++; }
  return v[0].k;
}
