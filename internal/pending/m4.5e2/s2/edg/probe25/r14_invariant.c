#include <cerastes.h>
#include <stddef.h>
int f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p, n)) { int i = 0;
 CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_range(p + 1, n))
 CERASTES_DECREASES(n - i)
 while (i < n) { i++; }
 return 0; }
