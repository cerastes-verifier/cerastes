#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + -1, n)) { return 0; }
