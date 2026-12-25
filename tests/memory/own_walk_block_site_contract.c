// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421 (was the listed limit of 0077 item 8): a kept walk in a function whose contract hands the head over by its block site: the give-back returns the folded list and the node is opened again before the `ensures`
// Pre-registered from record 0077 (S14) as a must-fail test; its verdict changed with question 1421 (the owner, 2026-12-25)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_from(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 0;
    n = n->next;
  }
}
