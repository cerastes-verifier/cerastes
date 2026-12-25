// expect: error leak @ L36
// mode: c23, c++20
// twin: tests/memory/own_walk_in_walk_sublist.c
// Pins: 0077 items 5 and 9, the link row: the inner walk of a walk inside a walk passes two nodes in one iteration
// Registered from record 0077 (S14) when the slow tree walks were made smaller: the category written before its first run, on the line the program marks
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
      if (u != NULL) {
        u = u->next;
      }
    }  // <- here
    t = t->next;
  }
  return k;
}
