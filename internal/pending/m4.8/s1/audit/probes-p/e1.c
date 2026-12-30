#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
#define LIVE2 CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
int *e0(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, p <= r) { return q; }
long u0(void) { struct S s; int *r = e0(&s.x, &s.y, 1); return r - &s.x; }
int *e1(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, !!(p <= r)) { return q; }
long u1(void) { struct S s; int *r = e1(&s.x, &s.y, 1); return r - &s.x; }
int *e2(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, !(r < p)) { return q; }
long u2(void) { struct S s; int *r = e2(&s.x, &s.y, 1); return r - &s.x; }
int *e3(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, (p <= r) == 1) { return q; }
long u3(void) { struct S s; int *r = e3(&s.x, &s.y, 1); return r - &s.x; }
int *e4(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, r == q && p <= r) { return q; }
long u4(void) { struct S s; int *r = e4(&s.x, &s.y, 1); return r - &s.x; }
int *e5(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, r == q && !!(p <= r)) { return q; }
long u5(void) { struct S s; int *r = e5(&s.x, &s.y, 1); return r - &s.x; }
int *e6(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, r == q && (x == 0 || p <= r)) { return q; }
long u6(void) { struct S s; int *r = e6(&s.x, &s.y, 1); return r - &s.x; }
int *e7(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, (p <= r) ? 1 == 1 : 1 == 0) { return q; }
long u7(void) { struct S s; int *r = e7(&s.x, &s.y, 1); return r - &s.x; }
int *e8(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, x != 0 ? p <= r : 1 == 0) { return q; }
long u8(void) { struct S s; int *r = e8(&s.x, &s.y, 1); return r - &s.x; }
int *e9(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, r == q && !(r < p)) { return q; }
long u9(void) { struct S s; int *r = e9(&s.x, &s.y, 1); return r - &s.x; }
int *e10(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, (r == q) == (p <= r)) { return q; }
long u10(void) { struct S s; int *r = e10(&s.x, &s.y, 1); return r - &s.x; }
int *e11(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, x == 0 || (r == q && p <= r)) { return q; }
long u11(void) { struct S s; int *r = e11(&s.x, &s.y, 1); return r - &s.x; }
int *e12(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, (x != 0 ? r >= p : 1 == 0) && r == q) { return q; }
long u12(void) { struct S s; int *r = e12(&s.x, &s.y, 1); return r - &s.x; }
int main(void) { return 0; }
