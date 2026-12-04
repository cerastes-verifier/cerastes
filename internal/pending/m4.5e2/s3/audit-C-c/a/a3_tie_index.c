// audit C-c A.1: a class whose index is i + d or i - d inside f, with an argument offset too. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool le_next(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] <= a[i + 1]; }
CERASTES_PURE bool lt_mix(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i + 1] < b[i]; }
CERASTES_PURE bool le_prev(int i, const int *a, const int *b, int n) { return !(1 <= i && i < n) || a[i - 1] <= b[i]; }
void n1(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le_next, p + 1, n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void m01(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(lt_mix, p, p + 1, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void m10(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(lt_mix, p + 1, p, n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void v01(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(le_prev, p, p + 1, n - 1)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void v21(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le_prev, p + 1, &p[2], n - 2)) CERASTES_ENSURES(cerastes_reads_range(p, n)) { (void)p; (void)n; }
void okn1(void) { int a[4] = {9, 1, 2, 3}; n1(a, 4); }
void wn1a(void) { int a[4] = {0, 1, 3, 2}; n1(a, 4); /*W*/ }
void wn1b(void) { int a[4] = {0, 2, 1, 3}; n1(a, 4); /*W*/ }
void wm01a(void) { int a[3] = {3, 2, 1}; m01(a, 3); /*W*/ }
void wm01b(void) { int a[3] = {1, 2, 3}; m01(a, 3); /*W*/ }
void wm01c(void) { int a[3] = {2, 2, 2}; m01(a, 3); /*W*/ }
void okm10(void) { int a[4] = {5, 6, 3, 4}; m10(a, 4); }
void wm10a(void) { int a[4] = {5, 6, 3, 6}; m10(a, 4); /*W*/ }
void wm10b(void) { int a[4] = {3, 6, 3, 4}; m10(a, 4); /*W*/ }
void okv01(void) { int a[3] = {1, 9, 2}; v01(a, 3); }
void wv01a(void) { int a[3] = {3, 9, 2}; v01(a, 3); /*W*/ }
void okv21(void) { int a[4] = {9, 1, 9, 2}; v21(a, 4); }
void wv21a(void) { int a[4] = {9, 3, 0, 2}; v21(a, 4); /*W*/ }
int cn1(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le_next, p + 1, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[1] <= p[2]); CERASTES_CHECK(p[2] <= p[3]); return 0; }
int cn1w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le_next, p + 1, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[0] <= p[1]); /*W*/
  return 0; }
int cm01v(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(lt_mix, p, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(n == 1); return 0; }
int cv21(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le_prev, p + 1, &p[2], n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[1] <= p[3]); return 0; }
int cv21w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(le_prev, p + 1, &p[2], n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{ CERASTES_CHECK(p[0] <= p[2]); /*W*/
  return 0; }
