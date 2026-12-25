// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_for_append.c
// Pins: 0077 item 10: a `for` condition and step over a cursor that may be null
// Pre-registered from record 0077 item 10 (S14), before any run on a build with the dereference in a condition
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_append(struct node *n, struct node *m)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  for (c = n; c->next != NULL; c = c->next) {  // <- here
  }
  c->next = m;
}
