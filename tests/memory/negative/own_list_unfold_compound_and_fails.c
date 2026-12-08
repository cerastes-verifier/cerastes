// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_compound.c
// Pins: 0071 item 6, a compound assignment on `n->value`: the `unfold` is inserted before it (no `permission` error at the statement) and the `check` that the new value is 0 fails for its own reason (`&= 7` leaves any of 0 to 7): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_and(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value &= 7;
  CERASTES_CHECK(n->value == 0);  // <- here
}
