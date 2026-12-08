// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_comma.c
// Pins: 0071 item 6, a comma expression statement: the `unfold` is inserted (no `permission` error at the statement) and the `check` of the first operand's value fails for its own reason, since the second store wins: one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_comma(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value = 1, n->value = 2;
  CERASTES_CHECK(n->value == 1);  // <- here
}
