#include <cerastes.h>
#include <stddef.h>
struct in { int k; bool on; };
struct stack { int top; int items[4]; struct in w; };
struct stack gs;
int gcnt;
bool gon;
int ga[4];
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool between(int i, const int *a, int lo, int hi) { return !(lo <= i && i < hi) || a[i] >= 0; }
CERASTES_PURE bool flagged(int i, const int *a, bool on) { return !(on && 0 <= i && i < 4) || a[i] >= 0; }
void f(const struct stack *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(gcnt) && gcnt == 2 && cerastes_forall(nonneg, p->items, gcnt))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(gcnt))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(nonneg, p->items, gcnt))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { ++i; }
  (void)p;
}
