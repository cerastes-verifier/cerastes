#include <cerastes.h>
struct s { const int n; int items[4]; };
struct h { const int n; int k; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void bump(struct h *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->k = 1; }
void hw_1(struct h *p, int *a)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 3 && cerastes_forall(nonneg, a, p->n))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_range(a, 4))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, a, p->n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { bump(p); i = i + 1; }
  CERASTES_CHECK(cerastes_forall(nonneg, a, 4)); } // WRONG a
void hw_2(struct h *p, int *a)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 3 && cerastes_forall(nonneg, a, p->n))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_range(a, 4))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, a, p->n)) // WRONG b
  CERASTES_DECREASES(1 - i)
  while (i < 1) { *(int *)&p->n = 4; i = i + 1; } }
void hw_3(struct h *p, int *a)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 3 && cerastes_forall(nonneg, a, p->n))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_range(a, 4))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p->n == 3 && cerastes_forall(nonneg, a, p->n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { bump(p); i = i + 1; }
  CERASTES_CHECK(false); } // WRONG c
int hw_4(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 4))
{ struct h x = {3, 0}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, a, x.n)) // LOST d (x.n forgotten: bump does not restate it)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { bump(&x); i = i + 1; }
  return x.k; }
