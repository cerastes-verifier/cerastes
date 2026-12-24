#include "base.h"
void scan_extra(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;
    }
    i++;
  }
} /*F leak (reported at the end or at the return)*/

void scan_short(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  struct node *t = *a;
  if (t == NULL) {
    CERASTES_UNFOLD(nodes(t));
  }
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return; /*F permission*/
    }
    i++;
  }
} /*F permission*/

void scan_copy(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      *a = *b;
      return; /*F permission*/
    }
    i++;
  }
}

void scan_false(struct node **a, struct node **b, int n)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      CERASTES_CHECK(false); /*F check*/
      return;
    }
    i++;
  }
  CERASTES_CHECK(false); /*F check*/
}
