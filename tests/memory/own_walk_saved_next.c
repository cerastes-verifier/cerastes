// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 1 and 5: a walk that saves the next pointer in a local of the body and goes on along it (`v = x`): the positive twin of the walks that clear the link behind them
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_zero_saved(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *x = n->next;
    n->value = 0;
    n = x;
  }
}
