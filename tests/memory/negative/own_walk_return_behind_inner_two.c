// expect: error leak @ L41
// mode: c23, c++20
// twin: tests/memory/own_walk_return_behind_inner.c
// Pins: 0077 item 5, the link row in the landing of a `return` behind an inner walk: the outer walk passed two nodes before it
// Pre-registered from record 0077 (S14), before this test's first run; item 5: the rows at a jump are reported at the jump
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int f(struct node *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  while (k < 10) {
    int two = 0;
    if (t != NULL && k == 3) {
      t = t->next;
      if (t != NULL) {
        t = t->next;
      }
      two = 1;
    }
    struct node *u = NULL;
    if (t != NULL) {
      u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        if (u->value == 5) {
          break;
        }
        u = u->next;
      }
    }
    if (u != NULL || two == 1) {
      return 2;  // <- here
    }
    if (t != NULL) {
      t = t->next;
    }
    k++;
  }
  return 0;
}
