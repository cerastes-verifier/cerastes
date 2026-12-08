// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 9 at a back edge: the body opens the new `n` and the node after it and READS the value of the second (`int v = k->value; if (v < 0) abort();`: a read is what Silicon's termination plugin keeps its nested fact through; the write is the limit own_list_limit_loop_write_refold.c), the written `CERASTES_FOLD(cerastes_owns_block(k))` closes `k`, and the back edge's fold on demand closes `n` one node deep over `k`'s list
// Pre-registered from record 0071 items 8 and 9, before any run; verifies in both modes once Part C lands (UNSURE: two nested refolds under the measure; S58 (m) saw one; FIRST-RUN CORRECTION by the orchestrator's decision after the il-analyst's diagnosis (il-analyst-c2-report-2.md (a), diag/v1.c): the draft's `k->value = 0` write made `termination` fail, the read verifies)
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
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      struct node *k = n->next;
      if (k != NULL) {
        int v = k->value;
        if (v < 0) {
          abort();
        }
        CERASTES_FOLD(cerastes_owns_block(k));
      }
    }
  }
}

