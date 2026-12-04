#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
void e1(int *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i])) { take1(&p[i]); }
void e2(int *p, int i) CERASTES_REQUIRES(cerastes_owns(*(p + i)) && 0 <= i) CERASTES_ENSURES(cerastes_owns(*(p + i))) { take1(p + i); }
void e3(int *p CERASTES_MUST_INIT, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i])) { (void)p; }
int rd(const int *p, int i) CERASTES_REQUIRES(cerastes_reads(p[i]) && 0 <= i) CERASTES_ENSURES(r, cerastes_reads(p[i]));
int c1(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q)) { return rd(q, 1); }
int c2(void) { CERASTES_UNINIT int a[3]; a[0] = 1; return rd(a, 1); }
void e4(struct P *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i])) { take1(&p[i].y); }
void e5(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 2, n) && 1 <= n && n <= 9) CERASTES_ENSURES(cerastes_owns_range(p + 2, n)) { int i = 0; take1(&p[2]);
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { i++; } }
void e6(struct A *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 9) CERASTES_ENSURES(cerastes_owns_range(p, n)) { p[n].a[2] = 7; }
void e7(struct A *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 9) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { p[0].z = 7; }
