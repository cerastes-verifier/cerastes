// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_switch_body.c
// Pins: 0071 item 6, a statement in a `switch` body: the `unfold` is inserted before `n->value = 1;` (no `permission` error) and the `check` that follows fails for its own reason (the cell holds 1): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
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
      CERASTES_CHECK(n->value == 2);  // <- here
      break;
    default:
      break;
  }
}
