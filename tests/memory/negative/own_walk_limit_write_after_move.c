// expect: error termination @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_write_each.c
// Pins: a walk that writes the node it has just moved to is `termination` (the older limit of record 0071, D5, on the walk's measure, its instance; M8); the mended form writes before it moves
// Registered from il-analyst-v-c's probe (S14 session 1, report 1 section 7), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_rest(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    p = p->next;
    if (p != NULL) {
      p->value = 1;
    }
  }
}
