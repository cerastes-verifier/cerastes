#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void setb(struct s *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < 4 && v >= 0)
    CERASTES_REQUIRES(cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, p->items, p->n))
{ p->items[i] = v; }
struct s g = {3, {1, 2, 3, -4}};
void wg_1(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{ setb(&g, 0, 7); CERASTES_CHECK(cerastes_forall(nonneg, g.items, 4)); } // WRONG a
void wg_2(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(nonneg, g.items, g.n)) // WRONG b
{ g.items[2] = -1; }
void wg_3(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.n == 3 && cerastes_forall(nonneg, g.items, g.n))
    CERASTES_ENSURES(cerastes_owns(g))
{ setb(&g, 0, 7); CERASTES_CHECK(false); } // WRONG c
void wg_4(void)
    CERASTES_REQUIRES(cerastes_owns(g.items) && cerastes_forall(nonneg, g.items, g.n)) // WRONG d
    CERASTES_ENSURES(cerastes_owns(g.items))
{ g.items[0] = 1; }
int main(void)
{ CERASTES_CHECK(cerastes_forall(nonneg, g.items, g.n + 1)); // WRONG e
  return 0; }
