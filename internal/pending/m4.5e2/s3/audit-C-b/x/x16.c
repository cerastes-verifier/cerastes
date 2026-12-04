#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && cerastes_reads(*q) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && cerastes_reads(*q) && r == *q) { (void)p; return *q; }
int cl(void) { int a[4] = {5, 6, 7, 8}; int x = f(a, &a[2], 3); CERASTES_CHECK(x == 7); a[2] = 1; return x; }
int cl0(void) { int a[4] = {5, 6, 7, 8}; int x = f(a, &a[0], 3); CERASTES_CHECK(x == 5); a[0] = 1; return x; }
int cl2(const int *s, int m) CERASTES_REQUIRES(cerastes_reads_range(s + 1, m) && 4 <= m && m <= 50) CERASTES_ENSURES(r, cerastes_reads_range(s + 1, m)) { return f(s + 1, s + 2, 2); }
