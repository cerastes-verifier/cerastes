// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 7 and 8: the list is given back right after the walk (the cursor is not used again), so the head may be read through the copy `h`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_first_or_last(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *h = n;
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->value;
    n = n->next;
  }
  if (h != NULL) {
    last = h->value;
  }
  return last;
}
