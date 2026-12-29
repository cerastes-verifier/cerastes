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
void setk(struct s *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < 4 && v >= 0)
    CERASTES_REQUIRES(cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n))
{ p->items[i] = v; }
int wp_false(void)
{ struct s x = {3, {1, 2, 3, -4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= x.n && x.n <= 4 && cerastes_forall(nonneg, x.items, x.n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { setb(&x, i, 1); i = i + 1; }
  CERASTES_CHECK(false); // WRONG a
  return 0; }
int wp_lost(void)
{ struct s x = {3, {1, 2, 3, -4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= x.n && x.n <= 4 && cerastes_forall(nonneg, x.items, x.n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { setb(&x, i, 1); i = i + 1; }
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, 4)); // WRONG b
  return 0; }
int wp_inbody(void)
{ struct s x = {3, {1, 2, 3, -4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= x.n && x.n <= 4 && cerastes_forall(nonneg, x.items, x.n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { setb(&x, i, 1); CERASTES_CHECK(x.n == 3); i = i + 1; } // LOST c
  return 0; }
