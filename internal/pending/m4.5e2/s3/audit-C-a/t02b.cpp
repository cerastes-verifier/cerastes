// audit C-a item 6: old(q - p), C++ spelling
#include <cerastes.h>
long o2(int *p, int *q, int n) CERASTES_REQUIRES(cerastes::owns_range(p, n) && 0 <= n && p <= q && q <= p + n) CERASTES_ENSURES(r, cerastes::owns_range(p, n) && r == cerastes::old(q - p)) { (void)n; return q - p; }
