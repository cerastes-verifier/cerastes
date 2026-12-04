// audit C-c B/G: the caller's place in a call's message when the offset or the index multiplies or subtracts a parameter that the call passes as an expression. W-marked lines must fail
#include <cerastes.h>
int s2k(const int *p, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 2 * k, n) && 0 <= k && k <= 10 && 0 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p + 2 * k, n)) { (void)p; (void)k; (void)n; return 0; }
int smk(const int *p, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(p + (10 - k), n) && 0 <= k && k <= 10 && 0 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p + (10 - k), n)) { (void)p; (void)k; (void)n; return 0; }
int e2k(const int *p, int k) CERASTES_REQUIRES(cerastes_reads(p[2 * k]) && 0 <= k && k <= 10) CERASTES_ENSURES(r, cerastes_reads(p[2 * k])) { return p[2 * k]; }
int cnt(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, 2 * n) && 0 <= n && n <= 10) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, 2 * n)) { (void)p; (void)n; return 0; }
int u1(void) { int a[12]; int i = 1; a[0] = 0; return s2k(a, i + 1, 2); /*W*/ }
int u2(void) { int a[12]; int i = 1; a[0] = 0; return smk(a, i + 1, 2); /*W*/ }
int u3(void) { int a[12]; int i = 1; a[0] = 0; return e2k(a, i + 1); /*W*/ }
int u4(void) { int a[12]; int i = 1; a[0] = 0; return cnt(a, i + 1); /*W*/ }
int p1(int *q, int i) CERASTES_REQUIRES(cerastes_owns_range(q, 3) && i == 1) CERASTES_ENSURES(r, cerastes_owns_range(q, 3)) { return s2k(q, i + 1, 2); /*W*/ }
int p2(int *q, int i) CERASTES_REQUIRES(cerastes_owns_range(q, 3) && i == 1) CERASTES_ENSURES(r, cerastes_owns_range(q, 3)) { return e2k(q, i + 1); /*W*/ }
