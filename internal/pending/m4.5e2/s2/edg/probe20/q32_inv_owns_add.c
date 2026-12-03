#include <cerastes.h>

void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(cerastes_owns_range(p, n)) {
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && q == p + i && cerastes_owns(*(q + 1)))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i++; q++; }
}
