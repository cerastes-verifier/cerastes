#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
#define LIVE2 CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
typedef long cmp_s(int *p, int *q) LIVE2 CERASTES_REQUIRES(p <= q);
typedef long cmp_c(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q));
/* refused */
long f_s(int *p, int *q) LIVE2 CERASTES_REQUIRES(p <= q) { return q - p; }
long f_c(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { (void)p; (void)q; return 0; }
/* refused */
long t0(void) { cmp_c *f = f_s; struct S s; return f(&s.x, &s.y); }
long t1(void) { cmp_s *f = f_c; struct S s; return f(&s.x, &s.y); }
long t2(void) { cmp_c *f = f_c; struct S s; return f(&s.x, &s.y); }
long t3(void) { cmp_s *f = f_s; int v[3]; return f(v, v + 2); }
/* refused */
/* refused */
/* refused */
long t7(cmp_c *f) CERASTES_REQUIRES(f != NULL) { struct S s; return f(&s.x, &s.y); }
long t8(cmp_s *f) CERASTES_REQUIRES(f != NULL) { struct S s; return f(&s.x, &s.y); }
long t9(void) { return t7(f_s); }
int main(void) { return 0; }
