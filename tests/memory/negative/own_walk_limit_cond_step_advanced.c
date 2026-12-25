// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/own_walk_for_step.c
// Pins: 0077 item 10 (listed limit, a false alarm): the step reads the node it has just advanced to (`c = c->next, s = c != NULL ? c->value : 0`); the step's `unfold`s stand before the whole step
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_last_value(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c;
  int s = 0;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  for (c = h; c != NULL; c = c->next, s = c != NULL ? c->value : 0) {  // <- here
  }
  return s;
}
