// audit C-c C (rows M4, G2b): a function that returns a range at an offset after giving one element of it away: the return rows, and what stands behind them
#include <cerastes.h>
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { take1(&p[2]); return 0; /*W*/ }
