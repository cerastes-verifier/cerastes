#include <cerastes.h>
#include <stddef.h>
int f(int *p, int *q, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(*q) && cerastes_owns_range(p + *q, n)) { return 0; }
