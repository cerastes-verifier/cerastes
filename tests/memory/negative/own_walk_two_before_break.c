// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/own_walk_break.c
// Pins: 0077 item 5, the link row: the passed node no longer points to the next cursor, at a jump: two nodes are passed before `break`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 5: the rows at a jump are reported at the jump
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
  while (n != NULL) {
    if (n->value == key) {
      found = true;
      n = n->next;
      if (n != NULL) {
        n = n->next;
      }
      break;  // <- here
    }
    n = n->next;
  }
  return found;
}
