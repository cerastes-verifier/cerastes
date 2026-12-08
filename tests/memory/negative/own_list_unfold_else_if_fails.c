// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_else_if.c
// Pins: 0071 item 6, the condition of an `else if`: the `unfold` is inserted before the condition (no `permission` error there) and the `check` in its branch fails for its own reason (the cell may hold 1): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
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
    CERASTES_CHECK(n->value > 1);  // <- here
  }
}
