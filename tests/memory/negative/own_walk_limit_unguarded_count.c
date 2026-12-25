// expect: error overflow @ L21
// mode: c23, c++20
// twin: tests/memory/own_walk_holder_count.c
// Pins: 0077 'Not built': a list owned through members has no length: an unguarded count in a walk may overflow
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; the category was a guess, confirmed by the first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_count(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int k = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k)
  while (n != NULL) {
    k++;  // <- here
    n = n->next;
  }
  return k;
}
