// expect: error leak @ L42
// mode: c23, c++20
// twin: tests/memory/own_list_loop_break_open.c
// Pins: Audit B's loop note: a `return` out of a list loop with a node OPEN and nothing handed over: the `return` meets the function's end rows inside the loop, where the open node's block and the list `n->next` owns are held and the `requires` instance was not handed back (no `ensures`): `leak` at the function's closing brace (the return's end rows stand there)
// Pre-registered from 0071 item 8 ('a `return` leaves its loops and meets the function's end rows') and item 12, before any run; one error: `leak` at the function's closing brace (FIRST-RUN CORRECTION, question 160, the orchestrator's decision: the first draft put it at the `return`; the run reports the one leak at the closing brace, `an allocation`; UNSURE then: the line and that no second category stands: the unit's rows at a return in a predicate loop; the twin is the `break` version that hands the rest on)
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
      return;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  nodes_dispose(n);
}  // <- here
