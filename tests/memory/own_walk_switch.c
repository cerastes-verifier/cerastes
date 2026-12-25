// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7 (cold read, finding 8): the walk in a `case`, a `break` of the `switch` between the walk and its place: the list is given back before the `break`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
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
      break;
    }
    c->value = 1;
    break;
  }
  default:
    break;
  }
}
