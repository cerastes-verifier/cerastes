// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_for_init.c
// Pins: 0071 item 6, a `for` initialization as an expression: the `unfold` is inserted before the loop (no `permission` error) and the `check` after the loop fails for its own reason (the initialization stored 0): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_for_expr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (i = n->value = 0; i < 3; i++) {
  }
  CERASTES_CHECK(n->value == 1);  // <- here
}
