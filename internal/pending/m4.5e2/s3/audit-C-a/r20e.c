// audit C-a item 6: &p[1] as a value inside an atom's offset in a contract
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
void r20(int *p, int *q, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + ((&p[1] == q) ? 1 : 2), n)) { (void)p; (void)q; }
