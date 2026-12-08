// expect: rejected cerastes-unsupported_expression @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 8 'Loops' (Audit CL re-read, e6; home M8): a hand-over of a BLOCK SITE whose closure covers a list leaf (`stack_dispose`'s `requires` is `cerastes_owns_block(s)` over a `struct stack` holding a list) INSIDE a loop: the call's fold on demand would stand over the LOADED leaf `s->head`, the form the lint admits in a loop only over a bare variable or in a `return`'s tail and no consumer of record 0071 needs: refused at the call (the same hand-over outside a loop verifies: own_list_loop_dispose.c's `main`; a hand-over over a bare variable inside a loop verifies: own_list_loop_handover_null.c)
// Pre-registered from the il-analyst-clfix2 decision (the consumer rule, fail closed), before any run; one rejection at the call `stack_dispose(s)` (UNSURE: the tag, the il-analyst's choice: `unsupported_expression` or the call rules' tag; the line, the call)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct stack *s = (struct stack *)malloc(sizeof(struct stack));
    if (s == NULL) {
      abort();
    }
    s->head = NULL;
    stack_dispose(s);  // <- here
    i++;
  }
}
