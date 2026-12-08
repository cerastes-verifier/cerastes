// expect: error termination @ L36
// mode: c23, c++20
// twin: tests/memory/own_list_loop_in_switch.c
// Pins: 0071 item 10 inside a `switch` case: the body leaves `n` where it is: `termination` at the loop keyword
// Pre-registered from record 0071 item 10, before any run; one error: `termination` at the `while`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void dispose_by(struct node *n, int c)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  switch (c) {
    case 1:
      {
        CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
        while (n != NULL) {  // <- here
          n->value = 0;
        }
      }
      break;
    default:
      nodes_dispose(n);
      break;
  }
}
