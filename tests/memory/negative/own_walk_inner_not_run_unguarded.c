// expect: error null-dereference @ L21
// mode: c23, c++20
// twin: tests/memory/own_walk_inner_not_run.c
// Pins: 0077 item 9: without the test around the inner walk, the iteration with a null cursor reads through it
// Registered from record 0077 and Audit K (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_rounds(struct node *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  while (k < 10) {
    struct node *u = t->next;
    CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
    while (u != NULL) {
      u = u->next;
    }
    if (u != NULL) {
      k = 9;
    }
    if (t != NULL) {
      t = t->next;
    }
    k++;
  }
}
