#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + 1, n)) CERASTES_DECREASES(n) { return 0; }
