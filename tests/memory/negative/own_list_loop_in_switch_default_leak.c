// expect: error leak @ L46
// mode: c23, c++20
// twin: tests/memory/own_list_loop_in_switch.c
// Pins: 0071 item 12 at a function's end after a `switch`: the `default` path does not dispose the list: `leak` at the closing brace (the path through `case 1` holds only the loop's null instance)
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the function's closing brace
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
        while (n != NULL) {
          struct node *next = n->next;
          free(n);
          n = next;
        }
      }
      break;
    default:
      break;
  }
}  // <- here
