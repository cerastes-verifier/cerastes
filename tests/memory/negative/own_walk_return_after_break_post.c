// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/own_walk_return_after_break.c
// Pins: 0077 item 8: after the give-back the `ensures` is checked at the `return`: a result claimed to be non-null, though the list may be empty
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_scan(struct node *h, int key)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == key) {
      break;
    }
    n = n->next;
  }
  return h;  // <- here
}
