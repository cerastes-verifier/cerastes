#include <cerastes.h>

int g[4];
int *f(void) CERASTES_ENSURES(r, r == g + 1) { return g + 1; }
