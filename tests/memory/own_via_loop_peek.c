// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18 in a loop: a consuming loop reads `n->next->value`; the chain starts at a node variable, so it is opened where `n` is
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int count_neg(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, 0 <= r)
{
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= c && c <= 1)
  while (n != NULL) {
    if (n->next != NULL && n->next->value < 0) {
      c = 1;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return c;
}
