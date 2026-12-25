// fixture of the lint rule for the guarded `unfold` before a return's rows (record 0071 item 6, question 1421): a list on a parameter, at a return in a loop (a landing) and at the end of the body
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
}

void count(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  touch(h);
  int i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      return;
    }
    i++;
  }
}
