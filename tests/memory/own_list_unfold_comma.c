// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, the reader's `descend` path over an expression statement that is not a plain assignment: a comma expression statement (`n->value = 1, n->value = 2;`) and a conditional expression statement (`c ? (n->value = 1) : (n->value = 2);`) over a node are each the first use of `n` in their function; the reader inserts an `unfold` before the statement, the stores land in the node's cell and the `check` reads what was stored
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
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
  CERASTES_CHECK(n->value == 2);
}

void node_cond(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  c ? (n->value = 1) : (n->value = 2);
  CERASTES_CHECK(c ? n->value == 1 : n->value == 2);
}
