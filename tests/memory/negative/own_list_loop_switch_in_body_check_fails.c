// expect: error check @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_loop_switch_in_body.c
// Pins: 0071 item 6 in a list loop's switch: the `default` stores 2, so the `check` that the value is 1 may not hold: one `check` at the `check` (the open node on the other path does not add a `permission`)
// Pre-registered from record 0071 item 6, before any run; one error: `check` at the `check` line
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

void dispose_checked(struct node *n, int c)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    switch (c) {
      case 0:
        n->value = 1;
        break;
      default:
        n->value = 2;
        break;
    }
    CERASTES_CHECK(n->value == 1);  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
