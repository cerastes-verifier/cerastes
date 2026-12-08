// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_frame_mended.c
// Pins: 0071 'Listed limits' (Q-C5, deviation D4, provisional until Audit C confirms it only fails closed; home M8): a `return` INSIDE a predicate loop needs the function's end rows, and the site over `s` (the `ensures` hands it back) is in the frame, which the loop's state does not hold: `permission` at the `return`, a FALSE ALARM (the same return after the loop verifies: own_list_loop_return_frame_mended.c); never a proof
// Pre-registered from the il-analyst-c report 1 (section 5, Q-C5) and the orchestrator's answer, before any run; one error: `permission` at the `return` inside the loop (UNSURE: the line (the `return`) and the category (a `permission` for the site's cells; a second error for the site's liveness or token at the same line would be the same category and print once); `n == NULL` there so the loop's own instance is exempt from the leak row)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_clear_early(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  s->head = NULL;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n == NULL) {
      return 0;  // <- here
    }
  }
  return 0;
}
