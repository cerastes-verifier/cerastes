// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_assigned_in_cond_mended.c
// Pins: 0071 listed limit (pin, home M8; Audit B, SF3): a node variable assigned in the statement that dereferences it, `if ((m = n->next) != NULL && m->value > 0)`: the inserted `unfold` of `m` stands before the statement, over `m`'s old value, so the read of `m->value` reports `permission`; the assignment in a statement of its own (the twin) mends it
// Pre-registered from record 0071 item 6 (Audit B, SF3), before any run; one error: `permission` at the `if`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = NULL;
  if ((m = n->next) != NULL && m->value > 0) {  // <- here
    m->value = 0;
  }
  CERASTES_FOLD(cerastes_owns_block(m));
}
