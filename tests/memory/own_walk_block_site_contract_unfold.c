// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 8 and 0071 item 6, last bullet (question 1421, the owner's (b)): a written `CERASTES_UNFOLD` behind the walk still verifies; the lowering's exchange then finds the node open and does nothing
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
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
  CERASTES_UNFOLD(cerastes_owns_block(h));
}
