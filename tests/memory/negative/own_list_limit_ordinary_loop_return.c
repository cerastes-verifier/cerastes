// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_after_ordinary.c
// Pins: 0071 'Listed limits' (Q-C5, deviation D4 WIDENED by the orchestrator after il-analyst-c2-report-2.md (c), diag/c1.c; home M8): a `return` INSIDE an ordinary loop that does not carry what the `ensures` hands back (here the site over `s`) writes the function's end rows inside the loop body, where Silicon holds only the loop's invariants: `permission` at the `return`, a FALSE ALARM that needs no list (the same on `int *q`, on the Commit 2 binary too); the same return after the loop verifies (the twin)
// Pre-registered from the orchestrator's decision after il-analyst-c2-report-2.md (c), before any rerun; one error: `permission` at the `return` inside the loop (the first draft of own_list_loop_return_in_ordinary.c gave exactly it)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_probe(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= 3)
{
  (void)s;
  int i = 0;
  int found = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10 && 0 <= found && found <= 3)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    if (i == 3) {
      return found;  // <- here
    }
    i++;
  }
  return found;
}
