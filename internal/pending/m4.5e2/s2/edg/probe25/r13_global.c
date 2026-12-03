#include <cerastes.h>
#include <stddef.h>
int g[8];
int f(int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(g + 1, n)) { return 0; }
