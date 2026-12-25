// expect: error null-dereference @ L21
// mode: c23, c++20
// twin: tests/memory/own_walk_for_step.c
// Pins: 0077 item 10: with no test the step dereferences a null cursor
// Pre-registered from record 0077 item 10 (S14), before any run on a build with the dereference in a condition; the category and count are guesses
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_len(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, (h == NULL || cerastes_owns_block(h)) && 0 <= r)
{
  int k = 0;
  struct node *p;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
  for (p = h; ; p = p->next) {  // <- here
    if (k >= 1000) {
      break;
    }
    k++;
  }
  return k;
}
