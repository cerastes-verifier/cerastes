// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6 (the do-once exception, Audit B SF2): `do { ... } while (0)` is not a loop (record 0013's do-once), so the `unfold` the reader inserts before `n->value = 1;` inside it is lowered straight-line (not refused as a Part C loop); on the `break` path the node stays closed, so the `check` after it reads the value only when `c` is false
// Pre-registered from record 0071 item 6 (Audit B, SF2), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_do_once(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  do {
    if (c) {
      break;
    }
    n->value = 1;
  } while (0);
  CERASTES_CHECK(c || n->value == 1);
}
