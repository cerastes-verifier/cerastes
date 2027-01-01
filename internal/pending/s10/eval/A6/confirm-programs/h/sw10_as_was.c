#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(r, r == 2) { int r = 0; int i = 0; while (i < 3) CERASTES_INVARIANT(i >= 0 && i <= 3) CERASTES_DECREASES(3 - i) { switch (x) { case 1: i = i + 1; continue; default: break; } r = 2; i = i + 1; } return r; }
