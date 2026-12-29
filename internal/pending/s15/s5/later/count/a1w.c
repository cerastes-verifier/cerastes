#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void w_setneg(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 < p->n && p->n <= 4 && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(nonneg, p->items, p->n)) // WRONG a
{ p->items[0] = -1; }
int w_get(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 < p->n && p->n < 4 && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= 0) // WRONG b
{ return p->items[p->n]; }
void w_nobound(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->n && cerastes_forall(nonneg, p->items, p->n)) // WRONG c (count larger than the array)
    CERASTES_ENSURES(cerastes_reads(*p))
{ (void)p; }
void w_noperm(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(p->items) && cerastes_forall(nonneg, p->items, p->n)) // WRONG d (n not held)
    CERASTES_ENSURES(cerastes_owns(p->items))
{ (void)p; }
void w_vac(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(nonneg, p->items, p->n))
{ CERASTES_CHECK(false); } // WRONG e
void w_neg(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->n == -1 && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(nonneg, p->items, 1)) // WRONG f
{ (void)p; }
