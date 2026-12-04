#include <cerastes.h>
int g(int *p, int c, int n) CERASTES_REQUIRES((c ? cerastes_owns_range(p + 1, n) : 1) && 1 <= n && n <= 100) CERASTES_ENSURES(r, (c ? cerastes_owns_range(p + 1, n) : 1));
void set_at(int *p, int i, int v) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i && i <= 100) CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v);
int w1(int c) { int a[4] = {1, 2, 3, 4}; (void)g(a, c, 3);
  CERASTES_CHECK(a[1] == 2); /* W L5: c may be true */
  return a[0]; }
int ok1(int c) { int a[4] = {1, 2, 3, 4}; (void)g(a, c, 3); CERASTES_CHECK(a[0] == 1); return a[0]; }
int w2(int i) CERASTES_REQUIRES(0 <= i && i < 3) { int a[3] = {1, 2, 3}; set_at(a, i, 9);
  CERASTES_CHECK(a[0] == 1); /* W L9: i may be 0 */
  return a[0]; }
int ok2(int i) CERASTES_REQUIRES(1 <= i && i < 3) { int a[3] = {1, 2, 3}; set_at(a, i, 9); CERASTES_CHECK(a[0] == 1 && a[i] == 9); return a[0]; }
int w3(int i) CERASTES_REQUIRES(0 <= i && i <= 3) { int a[3] = {1, 2, 3};
  set_at(a, i, 9); /* W L13: i may be 3 */
  return a[0]; }
int w4(int *q) CERASTES_REQUIRES(cerastes_reads_range(q, 3)) CERASTES_ENSURES(r, cerastes_reads_range(q, 3)) {
  set_at(q, 1, 9); /* W L16: the caller holds a read fraction only */
  return 0; }
