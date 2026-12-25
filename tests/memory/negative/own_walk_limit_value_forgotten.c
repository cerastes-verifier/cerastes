// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_write_each.c
// Pins: 0077 'Not built': what the function knew of the nodes' values before a walk is not known after it
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; the category was a guess, confirmed by the first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_recall(struct node *h)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  h->value = 3;
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n = n->next;
  }
  CERASTES_CHECK(h->value == 3);  // <- here
}
