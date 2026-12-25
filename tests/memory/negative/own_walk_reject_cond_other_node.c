// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_cond_search.c
// Pins: 0077 item 10: the condition reads the cursor and a second pointer to a node, `o`, which is no cursor of the walk: refused, as before Part C
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_until(struct node *h, struct node *o)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && o != NULL && (o == NULL || cerastes_owns_block(o)))
    CERASTES_ENSURES((h == NULL || cerastes_owns_block(h)) && (o == NULL || cerastes_owns_block(o)))
{
  struct node *c = h;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL && c->value != o->value) {  // <- here
    c = c->next;
  }
}
