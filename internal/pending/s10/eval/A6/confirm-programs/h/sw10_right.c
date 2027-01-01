#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(r, r == 0) { int r = 0; int i = 0; CERASTES_INVARIANT(i >= 0 && i <= 3 && r == 0 && x == 1) CERASTES_DECREASES(3 - i) while (i < 3) { switch (x) { case 1: i = i + 1; continue; default: break; } r = 2; i = i + 1; } return r; }
