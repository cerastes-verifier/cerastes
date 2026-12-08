// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_for.c
// Pins: 0071 item 10 for a `for` loop (the keyword is `for`): implied measure, a body that opens the list and leaves `n`: `termination` at the `for`
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the `for` line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_peek_for(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  for (; n != NULL;) {  // <- here
    n->value = 0;
  }
}

