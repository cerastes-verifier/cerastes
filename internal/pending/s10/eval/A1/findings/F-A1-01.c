// H36: the call that holds live(h->p), live(h->e) stands in the left operand of `=`, free(p) in the right one.
// C++17 [expr.ass]/1 orders the right operand first: free(p) runs, then ordered(&h) orders two pointers into the freed block.
// In C the two operands are unsequenced (C23 6.5.16p3), so the same order is allowed.
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; };
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && 0 <= r && r <= 1)
{
  return h->p < h->e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, p + 1};
  a[ordered(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
