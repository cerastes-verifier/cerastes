#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE long twice(long d) { return d; }
void f(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && twice(q - p) >= 0) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { }
void g(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { CERASTES_CHECK(twice(q - p) >= 0); }
void h(int *p, int *q, size_t n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void k(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (q - p) + 1 == n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && -(q - p) <= n && ((q - p) & n) >= 0 && (q - p) / 2 <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m2(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && ((q - p) & n) >= 0) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m3(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (q - p) / 2 <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m4(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (q - p) >> 1 <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m5(int *p, int *q, long long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (long long)(q - p) <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void m6(int *p, int *q, int c, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (c ? q - p : 0L) <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; (void)c; }
void m7(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && ~(q - p) <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void ok1(int *p, int *q, long n) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p <= n) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) { (void)n; }
void ok2(int *p, int *q, int *r, int *s) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && cerastes_live(r) && cerastes_live(s) && p <= q && r <= s && q - p == s - r) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && cerastes_live(r) && cerastes_live(s)) { }
long code(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q)) { if (q - p == 3) { return 1; } return 0; }
