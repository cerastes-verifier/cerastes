#include <cerastes.h>
struct s { const int n; int items[4]; };
CERASTES_PURE int lastn(const int *a, int n) CERASTES_REQUIRES(0 < n && n <= 4 && cerastes_reads_range(a, 4)) { return a[n - 1]; }
void n1(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 < p->n && p->n <= 4)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 < p->n && p->n <= 4 && lastn(p->items, p->n) == 7)
{ p->items[p->n - 1] = 7; }
int c1(void)
{ struct s x = {3, {1, 2, 3, 4}}; n1(&x); CERASTES_CHECK(lastn(x.items, x.n) == 7); return x.n; }
int c2(void)
{ struct s x = {3, {1, 2, 3, 4}}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && 0 < x.n && x.n <= 4 && (i == 0 || lastn(x.items, x.n) == 7))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { n1(&x); i = i + 1; }
  CERASTES_CHECK(lastn(x.items, x.n) == 7);
  return x.n; }
