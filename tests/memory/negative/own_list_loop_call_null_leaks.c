// expect: error leak @ L38
// mode: c23, c++20
// twin: tests/memory/own_list_loop_call_null.c
// Pins: 0073 items 6, 12 and 16: the same counting loop that calls `nodes_dispose(NULL)` but allocates a node in each iteration and never hands it over: the iteration ends owning the node (the call's null instance covers nothing): one `leak` at the body's closing brace
// Pre-registered from record 0073 items 6, 12 and 16 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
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
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = i;
    nodes_dispose(NULL);
    i = i + 1;
  }  // <- here
}
