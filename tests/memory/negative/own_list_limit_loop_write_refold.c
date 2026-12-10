// expect: error termination @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_backedge_two_deep.c
// Pins: 0071 'Listed limits' (deviation D5, a listed limit, home M8: Silicon's termination plugin keeps no nested fact when the body WRITES a value into a node it then folds back; il-analyst-c2-report-2.md (a), diag/v2.c): the two-deep body of own_list_loop_backedge_two_deep.c with `k->value = 0` before the written fold: the back edge's fold on demand of `n` gives a snapshot the plugin cannot prove shorter than the head's: `termination` at the loop keyword, a FALSE ALARM (fails closed); the read in the twin verifies
// Pre-registered from the orchestrator's decision after il-analyst-c2-report-2.md (a), before any rerun; one error: `termination` at the `while` (the run of own_list_loop_backedge_two_deep.c's first draft gave exactly it at the loop keyword)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_poke(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      struct node *k = n->next;
      if (k != NULL) {
        k->value = 0;
        CERASTES_FOLD(cerastes_owns_block(k));
      }
    }
  }
}

