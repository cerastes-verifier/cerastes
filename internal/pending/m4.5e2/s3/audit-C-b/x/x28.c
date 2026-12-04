#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int z; };
int ga[6];
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
void f(int **pp, int n) CERASTES_REQUIRES(cerastes_owns_range(pp + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(pp + 1, n) && pp[1] == NULL) { pp[1] = NULL; }
void w(int **pp, int n) CERASTES_REQUIRES(cerastes_owns_range(pp + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(pp + 1, n)) { pp[0] = NULL; } /* W L7 */
int cl(void) { int x = 1; int *v[3] = {&x, &x, &x}; f(v, 2); CERASTES_CHECK(v[0] == &x && v[1] == NULL); return x; }
int clw(void) { int x = 1; int *v[3] = {&x, &x, &x}; f(v, 2); CERASTES_CHECK(v[2] == &x); return x; } /* W L9 */
