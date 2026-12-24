// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: an `if` whose condition reads through a link under `&&`
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_positive(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL && n->next->value > 0) {
    return 1;
  }
  return 0;
}
