// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 9 (Audit K's `c4_limit_null_outer`): an iteration of the outer kept walk that runs with a null cursor does not run the inner walk, so the inner give-back does not run either
// Registered from record 0077 and Audit K (S14), before this file's first run on a build with the ghost that says the inner walk ran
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
    struct node *u = NULL;
    if (t != NULL) {
      u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        u = u->next;
      }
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
