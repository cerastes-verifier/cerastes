// audit C-a item 7: in a CONTRACT nothing changes: a global base of the value form is refused, folded or not
#include <cerastes.h>
int g[8];
int c01(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && p != g + 1) { (void)p; return n; }               // L4
int c02(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p != g + 1) { (void)p; return n; }     // L5 later conjunct (C23 folds)
int c03(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && p != &g[1]) { (void)p; return n; }     // L6
int *c04(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r != g + 1) { (void)n; return p; }  // L7
