// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18 and question 1207: a `switch` first in the body of a consuming loop: the invariant holds `n`'s list, so the node is opened before the `switch`
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int count_kind(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, 0 <= r)
{
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->value) {
      case 1:
        c = 1;
        break;
      default:
        break;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return c;
}
