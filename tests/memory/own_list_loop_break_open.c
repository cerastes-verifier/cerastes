// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit B's loop note (auditor-report-B-1, section 7) and 0071 items 6 and 8: a `break` out of a list loop with a node OPEN: the `if` condition `n->value < 0` dereferences `n`, so the reader inserts the `unfold` before it (item 6) and the `break` leaves the loop with the node open (its cells, its token and the unit over `n->next` held, `P(n)` not); after the loop `nodes_dispose(n)` is a hand-over whose fold on demand (item 8) folds the open node back; on the normal exit `n == NULL`
// Pre-registered from record 0071 items 6 and 8 and 0070 audit D (break, continue and return met the leak rows), before any run; UNSURE: the record does not say what a `break` out of a list loop with a node open does; the design says the exit state carries the open node and the fold on demand at the call closes it: verifies in both modes (if the first run reports an error, the outcome is the record's gap: report to the orchestrator before correcting)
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
  nodes_dispose(n);
}
