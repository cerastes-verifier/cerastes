// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5 (cold read, finding 2): a `return` in a kept walk inside a kept walk, the inner one over the node's own list: the inner give-back, then the outer step, in the landing (trees: tests/long/memory/own_walk_return_in_inner_walk.c)
// Registered from record 0077 (S14) when the slow tree walks were made smaller, after a timing run in c23
#include <cerastes.h>
#include <stdlib.h>

struct item {
  CERASTES_OWNING struct item *next;
  int value;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct item *items;
};

bool nodes_items_have(struct node *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    struct item *u = t->items;
    CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
    while (u != NULL) {
      if (u->value == v) {
        return true;
      }
      u = u->next;
    }
    t = t->next;
  }
  return false;
}
