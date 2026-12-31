// right
#include <cerastes.h>

struct R { double d; int k; };
int tail(double a)
{
  struct R v[3] = {{a, 1}, {1.0, 1}, {1.0, 1}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v[i].d = 2.0; i++; }
  return v[0].k;
}
