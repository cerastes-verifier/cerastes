// expect: error termination @ L19
// mode: c23, c++20
// twin: tests/memory/own_walk_nested.c
// Pins: 0077 items 9 and 14: an outer loop that never advances, with a kept walk from `h` inside: the give-back does not feed the outer measure
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void spin(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) {  // <- here
    struct node *n = h;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      n = n->next;
    }
  }
}
