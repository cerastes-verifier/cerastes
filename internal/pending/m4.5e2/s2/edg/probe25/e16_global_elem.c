#include <cerastes.h>
#include <stddef.h>
int g[8];
int f(int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(g[1])) { return 0; }
