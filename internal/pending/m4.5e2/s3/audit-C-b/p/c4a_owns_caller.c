// audit C-b item 4: what a caller knows after a call of a callee with owns_range(p + k, n). OK lines verify; W lines must fail
#include <cerastes.h>
void scr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n));
int two(void) CERASTES_ENSURES(r, r == 2);
int ok_out(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, 2, 3); CERASTES_CHECK(a[0] == 1 && a[1] == 2 && a[5] == 6); return a[0]; }
int w_first(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, 2, 3);
  CERASTES_CHECK(a[2] == 3); /* W L10 */
  return a[0]; }
int w_last(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, 2, 3);
  CERASTES_CHECK(a[4] == 5); /* W L13 */
  return a[0]; }
int ok_derived(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a + 1, 1, 3); CERASTES_CHECK(a[0] == 1 && a[1] == 2 && a[5] == 6); return a[0]; }
int w_derived_first(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a + 1, 1, 3);
  CERASTES_CHECK(a[2] == 3); /* W L17 */
  return a[0]; }
int w_derived_last(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a + 1, 1, 3);
  CERASTES_CHECK(a[4] == 5); /* W L20 */
  return a[0]; }
int ok_side(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int i = 2; scr(a, i++, 3); CERASTES_CHECK(a[1] == 2 && a[5] == 6 && i == 3); return a[0]; }
int w_side(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int i = 2; scr(a, i++, 3);
  CERASTES_CHECK(a[2] == 3); /* W L24 */
  return a[0]; }
int ok_callarg(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, two(), 3); CERASTES_CHECK(a[1] == 2 && a[5] == 6); return a[0]; }
int w_callarg(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, two(), 3);
  CERASTES_CHECK(a[2] == 3); /* W L28 */
  return a[0]; }
int w_callarg_last(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, two(), 3);
  CERASTES_CHECK(a[4] == 5); /* W L31 */
  return a[0]; }
int w_too_long(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  scr(a, 4, 3); /* W L34 */
  return a[0]; }
int w_negk(int k) CERASTES_REQUIRES(k <= 2) { int a[6] = {1, 2, 3, 4, 5, 6};
  scr(a, k, 3); /* W L37: k may be negative (and the callee's 0 <= k) */
  return a[0]; }
int w_vac(void) { int a[6] = {1, 2, 3, 4, 5, 6}; scr(a, 2, 3);
  CERASTES_CHECK(0 == 1); /* W L40 */
  return a[0]; }
