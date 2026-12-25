// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_cond_search.c
// Pins: 0077 item 10: the condition reads the cursor before the null test
// Pre-registered from record 0077 item 10 (S14), before any run on a build with the dereference in a condition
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
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c->value != key && c != NULL) {  // <- here
    c = c->next;
  }
  return c != NULL;
}
