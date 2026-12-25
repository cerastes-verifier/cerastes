// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7: a `break` of the enclosing loop between the walk and its give-back place: the list is given back before the `break`
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_stamp(struct node *h, int k)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *c = h;
    if (c == NULL) {
      break;
    }
    CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
    for (;;) {
      struct node *next = c->next;
      if (next == NULL) {
        break;
      }
      c = next;
    }
    if (i == 3) {
      break;
    }
    c->value = i;
    i++;
  }
}
