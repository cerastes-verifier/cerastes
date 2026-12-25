// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/own_walk_switch.c
// Pins: 0077 item 7: the cursor's node is freed before a `break` of the `switch` that holds the give-back place
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows of a give-back before a jump are reported at the jump
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_mark_last(struct node *h, int mode, int skip)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  if (h == NULL) {
    return;
  }
  switch (mode) {
  case 0: {
    struct node *c = h;
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
    if (skip) {
      free(c);
      break;  // <- here
    }
    c->value = 1;
    break;
  }
  default:
    break;
  }
}
