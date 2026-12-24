// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a write through one link; the hand-over at the end closes both nodes
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void set_second(struct node *n, int v)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    n->next->value = v;
  }
}
