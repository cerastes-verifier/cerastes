// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7: a walk inside a block, its cursor used behind that block: the list is given back behind the last use in the outer block, and not at all on a path that did not walk (the guard of the give-back)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_mark(struct node *h, int walk, int stop)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  if (walk) {
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
  }
  if (stop) {
    return;
  }
  if (walk) {
    c->value = 1;
  }
}
