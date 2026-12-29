// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` member as the count of `cerastes_forall` in `requires` and `ensures`: after a write through `owns(*p)` with and without `p->n == cerastes_old(p->n)`, through `reads(*p)`, and with the array and the count in two atoms (record 0078 item 10 and record 0082 item 8)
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
int get(const struct s *p, int i)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < p->n && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= 0 && cerastes_forall(nonneg, p->items, p->n))
{ return p->items[i]; }
int named(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(p->items) && cerastes_reads(p->n) && 0 < p->n && p->n <= 4 && cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(r, cerastes_owns(p->items) && cerastes_reads(p->n) && r >= 0 && cerastes_forall(nonneg, p->items, p->n))
{ int t = p->items[0]; p->items[0] = 0; return t; }
