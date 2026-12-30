#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

struct H { int *p; };
void f(int c)
{
  int *g = c ? get() : get(); give(g);
  int *h; h = (give(g), get()); give(h);
  int *k; int *m = (k = get()); give(m); give(k);
  put(g); put(h); put(m);
}
void f2(void) { struct H h; h.p = get(); give(h.p); int *a[2]; a[0] = get(); a[1] = get(); give(a[0]); give(a[1]); put(a[0]); put(a[1]); put(h.p); }
void f3(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { int *g = get(); give(g); int *h = g; give(h); put(g); i = i + 1; }
}
int *f4(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { int *g = get(); give(g); int *h = get(); give(h); put(h); return g; }
