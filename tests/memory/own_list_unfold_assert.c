// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, `assert(e)` over a node read (decision 0015: an `assert` is a `check`): `assert(n->value == n->value);` is the first use of `n`; the inserted `unfold` stands before it
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
#include <cerastes.h>
#include <assert.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_assert(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  assert(n->value == n->value);
}
