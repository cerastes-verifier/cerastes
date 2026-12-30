// right
#include <cerastes.h>

struct R { int t[4095]; int k; };
int tail(void)
{
  struct R v[3] = {{{1}, 1}, {{1}, 1}, {{1}, 1}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].k = 4; v[i] = v[0]; i++; }
  return 0;
}
