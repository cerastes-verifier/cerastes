#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p, n)) { int *q = p;
 CERASTES_INVARIANT(cerastes_owns(q[1]))
 CERASTES_DECREASES(n)
 while (n > 100) { n--; }
 (void)q; return 0; }
