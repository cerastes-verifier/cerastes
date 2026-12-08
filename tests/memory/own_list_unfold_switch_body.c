// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, a statement in a `switch` body: `n->value = 1;` under `case 0:` is the first use of `n` on its path, the reader inserts the `unfold` before it, and the `default` path leaves the node closed (the return's fold on demand, item 8, closes it on the other path)
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_switch_body(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  switch (c) {
    case 0:
      n->value = 1;
      CERASTES_CHECK(n->value == 1);
      break;
    default:
      break;
  }
}
