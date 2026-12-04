// audit C-c A.2: a caller's rows for a callee whose quantifier is at an offset: derived bases, expressions. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int second(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0) { (void)n; return p[1]; }
int second_w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0) { (void)n; return p[0]; /*W*/ }
int last(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0) { return p[n - 1]; }
int d_ok(void) { int a[5] = {-1, -1, 2, 3, 4}; return second(a + 1, 4); }
int d_ok2(void) { int a[5] = {-1, -1, 2, 3, 4}; return second(&a[1], 4); }
int d_w1(void) { int a[5] = {1, 1, -2, 3, 4}; return second(a + 1, 4); /*W*/ }
int d_w2(void) { int a[5] = {1, 1, 2, 3, -4}; return second(a + 1, 4); /*W*/ }
int d_short(void) { int a[5] = {1, 1, 2, 3, -4}; return second(a + 1, 3); }
int d_long(void) { int a[5] = {1, 1, 2, 3, 4}; return second(a + 1, 5); /*W*/ }
int e_ok(int *q, int k) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && 0 <= k && k <= 2 && q[k + 1] == 1 && q[k + 2] == 2 && q[k + 3] == 3) CERASTES_ENSURES(r, cerastes_owns_range(q, 6))
{ return second(q + k, 4); }
int e_w(int *q, int k) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && 0 <= k && k <= 2 && q[k] == 1 && q[k + 1] == 1 && q[k + 2] == 2) CERASTES_ENSURES(r, cerastes_owns_range(q, 6))
{ return second(q + k, 4); /*W*/ }
int e_past(int *q, int k) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && 0 <= k && k <= 3 && q[k + 1] == 1 && q[k + 2] == 2) CERASTES_ENSURES(r, cerastes_owns_range(q, 6))
{ return second(q + k, 4); /*W*/ }
int s_ok(void) { int a[4] = {-1, 2, 3, 4}; int i = 0; int r = second(a + i++, 4); CERASTES_CHECK(i == 1); return r; }
int s_w(void) { int a[4] = {-1, -2, 3, 4}; int i = 0; return second(a + i++, 4); /*W*/ }
int rec(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) CERASTES_DECREASES(n)
{ if (n == 2) { return 0; } return rec(p + 1, n - 1); }
int rec_w(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && n <= 100 && cerastes_forall(nonneg, p + 2, n - 2)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) CERASTES_DECREASES(n)
{ if (n == 2) { return 0; } return rec_w(p + 1, n - 1) + rec(p, n); /*W*/ }
