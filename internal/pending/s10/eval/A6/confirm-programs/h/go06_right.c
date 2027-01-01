#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 9) { int r = 0; goto in; CERASTES_INVARIANT(r <= 9) CERASTES_DECREASES(5 - r) while (r < 5) { in: r = 9; } return r; }
