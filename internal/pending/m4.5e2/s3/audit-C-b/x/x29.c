#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int z; };
int ga[6];
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
int ok(void) { struct S s = {{1, 2, 3, 4}, 5}; scr(s.a, 1, 2); CERASTES_CHECK(s.a[0] == 1 && s.a[3] == 4 && s.z == 5); return s.z; }
int w1(void) { struct S s = {{1, 2, 3, 4}, 5}; scr(s.a, 1, 2); CERASTES_CHECK(s.a[1] == 2); return s.z; } /* W L7 */
int w2(void) { struct S s = {{1, 2, 3, 4}, 5}; scr(s.a, 1, 2); CERASTES_CHECK(s.a[2] == 3); return s.z; } /* W L8 */
int w3(void) { struct S s = {{1, 2, 3, 4}, 5}; scr(s.a, 2, 3); return s.z; } /* W L9: one past */
int okp(struct S *q) CERASTES_REQUIRES(cerastes_owns(*q) && q->a[0] == 1 && q->a[3] == 4) CERASTES_ENSURES(r, cerastes_owns(*q)) { scr(q->a, 1, 2); CERASTES_CHECK(q->a[0] == 1 && q->a[3] == 4); return 0; }
int wp(struct S *q) CERASTES_REQUIRES(cerastes_owns(*q) && q->a[1] == 1) CERASTES_ENSURES(r, cerastes_owns(*q)) { scr(q->a, 1, 2); CERASTES_CHECK(q->a[1] == 1); return 0; } /* W L11 */
