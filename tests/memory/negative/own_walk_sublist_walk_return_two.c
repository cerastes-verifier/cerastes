// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/own_walk_return_in_sublist_walk.c
// Pins: 0077 item 5, the link row, at a jump: the inner walk passes two nodes before a `return` that leaves both walks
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
        u = u->next;
        if (u != NULL) {
          u = u->next;
        }
        return true;  // <- here
      }
      u = u->next;
    }
    t = t->next;
  }
  return false;
}
