// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 items 8 and 10 (the entry row: "this loop's invariant needs the list `n` owns, which the function does not hold when the loop begins"): the function has no `requires`, so no instance of `n` is held at the loop's entry: one `permission` at the invariant clause, before Silicon's own entry check (as pred_loop_hold_entry_not_held.c for a user's predicate)
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the invariant line (UNSURE: the line is the invariant clause)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_loose(struct node *n)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

