#include <cerastes.h>
#include <stddef.h>
int f(int (*m)[3], int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(m + 1, n)) { return 0; }
