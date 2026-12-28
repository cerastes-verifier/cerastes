#include <cerastes.h>
int f(int c, int *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{ const int k = (int)sizeof(*((c, 1) ? (void *)(int)(float)0 : p)); return k; }
