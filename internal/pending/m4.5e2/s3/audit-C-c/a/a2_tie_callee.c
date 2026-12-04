// audit C-c A.1: the callee's side of the tie: what a body may conclude. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE bool le3(int i, const int *a, const int *b, const int *c, int n) { return !(0 <= i && i < n) || ((a[i] <= b[i]) == (b[i] < c[i])); }
int c01(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[0] <= p[1]); CERASTES_CHECK(p[2] <= p[3]); CERASTES_CHECK(p[n - 2] <= p[n - 1]); return 0; }
int c01w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[1] <= p[0]); /*W*/
  return 0; }
int c01v(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(0 == 1); /*W*/
  return 0; }
int c10(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p + 1, p, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[1] <= p[0]); CERASTES_CHECK(p[3] <= p[2]); return 0; }
int c10w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p + 1, p, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[0] <= p[1]); /*W*/
  return 0; }
int c12(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[1] <= p[2]); CERASTES_CHECK(p[2] <= p[3]); return 0; }
int c12w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[0] <= p[1]); /*W*/
  return 0; }
int c12v(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le2, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[3] <= p[2]); /*W*/
  return 0; }
int c012(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 5 <= n && cerastes_forall(le3, p, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK((p[0] <= p[1]) == (p[1] < p[2])); CERASTES_CHECK((p[2] <= p[3]) == (p[3] < p[4])); return 0; }
int c012w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 5 <= n && cerastes_forall(le3, p, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK((p[0] <= p[1]) == (p[2] < p[3])); /*W*/
  return 0; }
int c012v(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 5 <= n && cerastes_forall(le3, p, p + 1, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(0 == 1); /*W*/
  return 0; }
