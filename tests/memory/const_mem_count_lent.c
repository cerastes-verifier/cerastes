// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` member as the count of `cerastes_forall` over a local that is lent: the callee restates the count's bounds or its equality with the entry value (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: its program, run there on b6ab059196 (auditor-report-k.md)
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
int loc_b(void)
{ struct s x = {3, {1, 2, 3, -4}};
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, x.n));
  setb(&x, 0, 5);
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, x.n));
  return 0; }
int loc_k(void)
{ struct s x = {3, {1, 2, 3, -4}};
  setk(&x, 0, 5);
  CERASTES_CHECK(x.n == 3);
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, 3));
  return 0; }
