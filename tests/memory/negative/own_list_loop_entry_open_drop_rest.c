// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/own_list_loop_entry_open.c
// Pins: 0071 items 8 and 12 at a loop's entry: the branch that opened `n` stores NULL into `n->next` (`n->next = NULL`), so the list `n->next` owned stays in the frame, held by no holder of the loop: it is still held when the function returns: `leak` at the function's closing brace (the control own_list_loop_entry_open.c reads the value and leaves the node whole)
// Pre-registered from record 0071 items 8 and 12, before any run; one error: `leak` at the function's closing brace (FIRST-RUN CORRECTION, question 160: the first draft put it at the `return`; the run reports it at the closing brace, one line after)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_first_then_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int first = 0;
  if (n != NULL) {
    first = n->value;
    n->next = NULL;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return first;
}  // <- here

