#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int z; };
int ga[6];
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
int f(int *p, int *r, int n) CERASTES_REQUIRES(cerastes_owns_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && p[-1] < 100 && p[-1] > 0 && *(p - 1) + 1 > 1) CERASTES_ENSURES(x, cerastes_owns_range(r, n) && *(p - 1) == cerastes_old(p[-1])) { (void)p; (void)r; (void)n; return 0; }
int w(int *p, int *r, int n) CERASTES_REQUIRES(cerastes_owns_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && p[-1] < 100) CERASTES_ENSURES(x, cerastes_owns_range(r, n) && *(p - 1) == cerastes_old(p[-1])) { (void)p; (void)n; r[1] = 7; return 0; } /* W L7 */
