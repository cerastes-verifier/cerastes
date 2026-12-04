// audit C-c B/G: the `uninitialized` row at a call names the caller's place: an array, a derived base, an expression, a side effect, a conditional. W-marked lines must fail
#include <cerastes.h>
struct S { int v[4]; };
int sum3(const int *p) CERASTES_REQUIRES(cerastes_reads_range(p + 1, 3)) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, 3)) { (void)p; return 0; }
int sumk(const int *p, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && 0 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p + k, n)) { (void)p; (void)k; (void)n; return 0; }
int rd(const int *p, int i) CERASTES_REQUIRES(cerastes_reads(p[i]) && 0 <= i) CERASTES_ENSURES(r, cerastes_reads(p[i])) { return p[i]; }
int rdd(const int *p, int i) CERASTES_REQUIRES(cerastes_reads(*(p + i)) && 0 <= i) CERASTES_ENSURES(r, cerastes_reads(*(p + i))) { return *(p + i); }
int u1(void) { int a[5]; a[0] = 0; return sum3(a); /*W*/ }
int u2(void) { int a[6]; a[0] = 0; a[1] = 1; return sum3(a + 1); /*W*/ }
int u3(void) { int a[6]; int i = 1; a[0] = 0; return sumk(a, i + 1, 2); /*W*/ }
int u4(void) { int a[6]; int i = 0; a[0] = 0; return sumk(a + i++, 1, 2); /*W*/ }
int u5(void) { int a[3]; a[0] = 0; return rd(a, 1); /*W*/ }
int u6(void) { int a[3]; int j = 1; a[0] = 0; return rd(a + 1, j); /*W*/ }
int u7(void) { int a[3]; a[0] = 0; return rdd(a, 1); /*W*/ }
int u8(void) { int a[4]; a[0] = 0; return rd(&a[1], 2 - 1); /*W*/ }
int u9(int c) { int a[4]; int b[4]; a[0] = 0; b[0] = 0; return rd(c ? a : b, 1); /*W*/ }
int u10(void) { struct S s; s.v[0] = 0; return rd(s.v, 1); /*W*/ }
int u11(void) { int a[6]; int *q = a; a[0] = 0; a[1] = 1; return sum3(q + 1) + rdd(q + 1, 2); /*W*/ }
int ok1(void) { int a[5]; a[1] = 1; a[2] = 2; a[3] = 3; return sum3(a) + rd(a, 2) + rdd(a, 3); }
