#include <cerastes.h>
int b18(int *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2 && &*p + 1 != q) { (void)p; (void)q; return n; }
