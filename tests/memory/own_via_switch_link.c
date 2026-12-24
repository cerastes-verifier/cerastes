// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18 and question 1203: a `switch` on a node's member through a link
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_kind(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  switch (n->next->value) {
    case 1:
      return 1;
    default:
      return 2;
  }
}
