#include "base.h"
CERASTES_PURE int marks_count(struct node *n)
    CERASTES_REQUIRES(marks(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  return cerastes_unfolding(marks(n), n == NULL ? 0 : 1);
}
void k(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && marks_count(m) == 0)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes(m))
{
  (void)m;
  (void)a;
}
