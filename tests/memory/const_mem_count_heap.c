// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ has no `malloc` or `cerastes_owns_block` of a structure with a `const` member (record 0078 item 10: M5 brings `new`)
// Pins: a `const` member as the count of `cerastes_forall` over a heap object, before and after a call that lends it (record 0078 item 10 and record 0082 item 8)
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
int hp_ok(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) { return 0; }
  *(int *)&p->n = 3; p->items[0] = 1; p->items[1] = 2; p->items[2] = 3; p->items[3] = -4;
  CERASTES_CHECK(cerastes_forall(nonneg, p->items, p->n));
  setb(p, 0, 5);
  CERASTES_CHECK(p->n == 3 && cerastes_forall(nonneg, p->items, p->n));
  CERASTES_CHECK(cerastes_forall(nonneg, p->items, 3));
  free(p);
  return 0; }
