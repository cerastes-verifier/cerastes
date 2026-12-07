// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 12 (the leak rows of a unit with two block sites): a function that keeps a stack and a node as its two sites but also leaves a fresh `int` block behind: the token row of the unit (its two-site form, `offset_of(s) == 0 && ... || offset_of(n) == 0 && ...`) reports the single `leak` at the closing brace
// Pre-registered from the null fold's change (il-analyst report 9; probes build/m4.5f4/s1/fa/diag/A.c, As.c, B.c), before any run on the rebuilt binary and report 9 section 3; one error: `leak` at the closing brace (the token row of the two-site unit)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void keep_both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  int *t = (int *)malloc(sizeof(int));
  if (t == NULL) {
    abort();
  }
  (void)t;
}  // <- here
