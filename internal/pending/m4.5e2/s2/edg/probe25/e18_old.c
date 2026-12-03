#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1])) CERASTES_ENSURES(r, cerastes_owns(p[1]) && r == cerastes_old(p[1])) { return p[1]; }
