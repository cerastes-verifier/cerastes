// expect: error leak @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_loop_break_open.c
// Pins: Audit B's loop note: the same `break` with the node open, and the function does not hand the rest on: the open node (its block) and the list `n->next` owns are held at the function's end: `leak` at the closing brace (the normal exit holds only the null instance, which is exempt)
// Pre-registered from 0071 items 8 and 12 (the leak rows at a function's end), before any run; one error: `leak` at the closing brace (UNSURE: that the same-line same-category leaks of the block and the list print once, and that the break path's error is placed at the brace and not at the `break`)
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

void dispose_until_negative(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value < 0) {
      break;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
}  // <- here
