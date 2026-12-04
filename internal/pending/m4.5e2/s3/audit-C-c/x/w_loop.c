// audit C-c C (row L-in-range): a loop that gives one element of the function's range at an offset away: the loop's rows, and what stands behind them
#include <cerastes.h>
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_DECREASES(1 - i) while (i < 1) { take1(&p[2]); i++; } /*W*/
  return 0; }
