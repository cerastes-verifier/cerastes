// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_assert.c
// Pins: 0071 item 6, `assert(e)` over a node read: the `unfold` is inserted (no `permission` error) and the assertion fails for its own reason (the cell holds any `int`): one `check` error (decision 0015)
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `assert`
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
  assert(n->value == 1);  // <- here
}
