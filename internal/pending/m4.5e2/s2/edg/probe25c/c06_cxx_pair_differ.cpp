#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes::owns_range(p + 1, n)) CERASTES_ENSURES(cerastes::owns_range(p + 2, n)) { return 0; }
