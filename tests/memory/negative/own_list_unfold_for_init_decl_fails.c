// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_for_init.c
// Pins: 0071 item 6, a `for` initialization as a declaration: the `unfold` is inserted before the loop (no `permission` error at the declaration) and the `check` in the body fails for its own reason (`j` is any `int`): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_for_decl(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (int j = n->value; i < 3; i++) {
    if (j > 0) {
      abort();
    }
    CERASTES_CHECK(j == 5);  // <- here
  }
}
