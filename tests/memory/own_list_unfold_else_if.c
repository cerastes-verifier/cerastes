// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, the condition of an `else if`: the condition `n->value > 0` is the first use of `n` on its path; the reader inserts the `unfold` in the `else` branch before the nested `if`, and the `check` in its branch reads the same cell
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_else_if(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (c) {
    return;
  } else if (n->value > 0) {
    CERASTES_CHECK(n->value > 0);
  }
}
