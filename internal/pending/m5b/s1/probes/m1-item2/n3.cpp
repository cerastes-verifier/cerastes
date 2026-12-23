#include <cerastes.h>
int f(int x) [[cerastes::requires(x == 2)]] [[cerastes::ensures(r, r == 5)]];
int f(int x) { switch (x) { case ({ int r = 1; CERASTES_GHOST(r = 2); r; }): return 5; default: return 6; } }
