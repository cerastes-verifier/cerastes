#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int one(void) { return 1; }
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + one(), n)) { return 0; }
