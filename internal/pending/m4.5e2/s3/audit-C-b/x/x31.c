#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int z; };
int ga[6];
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
int ok(void) CERASTES_REQUIRES(cerastes_owns(ga) && ga[0] == 1 && ga[5] == 6) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(ga, 1, 4); CERASTES_CHECK(ga[0] == 1 && ga[5] == 6); return 0; }
int w1(void) CERASTES_REQUIRES(cerastes_owns(ga) && ga[1] == 1) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(ga, 1, 4); CERASTES_CHECK(ga[1] == 1); return 0; } /* W L7 */
int w2(void) CERASTES_REQUIRES(cerastes_owns(ga) && ga[4] == 1) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(ga, 1, 4); CERASTES_CHECK(ga[4] == 1); return 0; } /* W L8 */
int w3(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(ga, 3, 4); return 0; } /* W L9 */
int ok2(void) CERASTES_REQUIRES(cerastes_owns(ga) && ga[1] == 1 && ga[5] == 6) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(&ga[1], 1, 3); CERASTES_CHECK(ga[1] == 1 && ga[5] == 6); return 0; }
int w4(void) CERASTES_REQUIRES(cerastes_owns(ga) && ga[2] == 1) CERASTES_ENSURES(r, cerastes_owns(ga)) { scr(&ga[1], 1, 3); CERASTES_CHECK(ga[2] == 1); return 0; } /* W L11 */
