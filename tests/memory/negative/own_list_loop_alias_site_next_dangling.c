// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_loop_alias_site_next.c
// Pins: 0071 items 4, 8 and 12 (the control's must-fail twin): the same loop over the leaf's list beside the node's site, but the header node's `next` is never reset: the list the unit over `m->next` held is gone (the loop freed it), so the `ensures` site over `m` cannot be handed back with a live list under it: `permission` at the function's end (the `ensures` drops the `m->next == NULL` clause so that this is the only reason)
// Pre-registered from record 0071 items 4 and 8, before any run; one error: `permission` at the closing brace (UNSURE: `permission` or `leak`; the fold on demand of `m->next`'s list at the return)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_clear_rest(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(m))
    CERASTES_ENSURES(cerastes_owns_block(m))
{
  struct node *n = m->next;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}  // <- here
