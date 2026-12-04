// audit C-e text: a range atom at such an offset; L3
#include <cerastes.h>
int f(int *p, int n) CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p + (1 << 1), n)) CERASTES_ENSURES(r, cerastes_owns_range(p + (1 << 1), n)) { return p[2]; }
