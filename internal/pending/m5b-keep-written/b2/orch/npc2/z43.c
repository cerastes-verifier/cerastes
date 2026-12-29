#include <cerastes.h>
int f(int c, int *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{ static int g; static int *q = (1 ? &g : (void *)(int)(float)0); return q == 0; }
