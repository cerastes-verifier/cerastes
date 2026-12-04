// audit C-c A.1: two roots that may alias (q == p + 1 stated), with and without argument offsets. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
int al(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && q == p + 1 && cerastes_forall(le2, p, q, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ (void)q; CERASTES_CHECK(p[0] <= p[1]); CERASTES_CHECK(p[1] <= p[2]); return 0; }
int alw(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && q == p + 1 && cerastes_forall(le2, p, q, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ (void)q; CERASTES_CHECK(p[1] <= p[0]); /*W*/
  return 0; }
int alo(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && q == p + 1 && cerastes_forall(le2, p + 1, q + 1, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ (void)q; CERASTES_CHECK(p[1] <= p[2]); CERASTES_CHECK(p[2] <= p[3]); return 0; }
int alow(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && q == p + 1 && cerastes_forall(le2, p + 1, q + 1, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ (void)q; CERASTES_CHECK(p[0] <= p[1]); /*W*/
  return 0; }
int alov(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && q == p + 1 && cerastes_forall(le2, p + 1, q + 1, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ (void)q; CERASTES_CHECK(0 == 1); /*W*/
  return 0; }
void use_al(void) { int a[3] = {1, 2, 3}; (void)al(a, a + 1, 3); }
void use_al_w(void) { int a[3] = {1, 3, 2}; (void)al(a, a + 1, 3); /*W*/ }
void use_al_w2(void) { int a[3] = {1, 2, 3}; (void)al(a, a + 2, 3); /*W*/ }
void use_alo(void) { int a[4] = {9, 1, 2, 3}; (void)alo(a, a + 1, 4); }
void use_alo_w(void) { int a[4] = {0, 1, 3, 2}; (void)alo(a, a + 1, 4); /*W*/ }
void use_alo_w2(void) { int a[4] = {0, 2, 1, 3}; (void)alo(a, a + 1, 4); /*W*/ }
