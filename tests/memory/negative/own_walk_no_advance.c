// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_break.c
// Pins: 0077 items 5 and 14: on a match the walk does not advance, so the list measure does not decrease
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_has(struct node *n, int key)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  bool found = false;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    if (n->value == key) {
      found = true;
    } else {
      n = n->next;
    }
  }
  return found;
}
