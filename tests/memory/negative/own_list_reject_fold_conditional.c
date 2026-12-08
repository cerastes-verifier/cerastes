// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_FOLD(cerastes_owns_block(n == NULL ? m : n))`: the argument is a conditional expression, not a pointer variable: `unsupported_annotation` at the `fold`
// Pre-registered from record 0071 item 9 and edg-backend report 2 (pin 2, probe p/w2.c f_expr), before any run; one rejection at the `fold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void fold_conditional(struct node *n, struct node *m)
{
  CERASTES_FOLD(cerastes_owns_block(n == NULL ? m : n));  // <- here
}
