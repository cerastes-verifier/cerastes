// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 5, 6 and 16 (the program of the lint fixture scripts/testdata/predicates/list_loop_call_null.c): a call `nodes_dispose(NULL)` inside an ORDINARY counting loop: the call's fold on demand stands over the literal `null` in the loop (the empty instance), which makes the loop a predicate loop by item 8's call trigger with an integer invariant; the lint now admits the form
// Pre-registered from record 0073 items 6 and 16 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; verifies in both modes (the fixture's first run: verified in c23)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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

void spin(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    nodes_dispose(NULL);
    i = i + 1;
  }
}
