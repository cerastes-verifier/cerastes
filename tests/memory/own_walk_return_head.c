// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 6, K1's row: the function hands the walked list back by its result, so the row's exemption for the head applies
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_keep(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n = n->next;
  }
  return h;
}
