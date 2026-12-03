#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n, int k) CERASTES_REQUIRES(n > 2 && k >= 0 && cerastes_owns_range(k + p, n)) { return 0; }
