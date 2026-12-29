// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ has no `malloc` or `cerastes_owns_block` of a structure with a `const` member (record 0078 item 10: M5 brings `new`)
// Pins: a `const` member as the count of `cerastes_forall` over a heap block in a loop: the owner keeps the other half over `owns(*p)` calls, and writes the count through a cast (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: its program, run there on b6ab059196 (auditor-report-k.md)
#include <cerastes.h>
struct s { const int n; int items[4]; };
struct h { const int n; int k; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void bump(struct h *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->k = 1; }
void hb(struct h *p, int *a)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 3 && cerastes_forall(nonneg, a, p->n))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 3 && cerastes_forall(nonneg, a, p->n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p->n == 3 && cerastes_forall(nonneg, a, p->n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { bump(p); a[p->n] = -1; i = i + 1; } }
void shrink(struct h *p, int *a)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, a, p->n))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_range(a, 4) && p->n == 0)
{ CERASTES_INVARIANT(0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, a, p->n))
  CERASTES_DECREASES(p->n)
  while (p->n > 0) { *(int *)&p->n = p->n - 1; a[p->n] = -1; } }
