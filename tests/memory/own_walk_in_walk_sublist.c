// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 6 and 9: a walk inside a walk, over the node's own list, of another predicate (over a subtree of the same predicate: tests/long/memory/own_walk_in_walk_other_subtree.c)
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

int nodes_count_items(struct node *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (t == NULL || cerastes_owns_block(t)) && 0 <= r)
{
  int k = 0;
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 1000)
  while (t != NULL) {
    struct item *u = t->items;
    CERASTES_INVARIANT((u == NULL || cerastes_owns_block(u)) && 0 <= k && k <= 1000)
    while (u != NULL) {
      if (k < 1000) {
        k++;
      }
      u = u->next;
    }
    t = t->next;
  }
  return k;
}
