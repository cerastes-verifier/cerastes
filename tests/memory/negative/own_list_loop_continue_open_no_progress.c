// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_continue_open.c
// Pins: Audit B's loop note: the same `continue` with the node open and `n` unchanged: the back edge folds the open node on demand and the measure (the list `n` owns, implied) does not get shorter: `termination` at the loop keyword
// Pre-registered from record 0071 items 8 and 10, before any run; one error: `termination` at the `while` (UNSURE: that the open node at the `continue`'s back edge adds no `permission` or `leak`)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void dispose_skipping(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    if (n->value < 0) {
      continue;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
