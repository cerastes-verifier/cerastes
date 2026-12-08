// expect: error leak @ L50
// mode: c23, c++20
// twin: tests/memory/own_list_loop_handover_nested.c
// Pins: 0071 item 8 'Loops' (Audit CL re-read, e3; Audit C: every fold a loop can hold meets a leak row, nested loops included): the outer body also allocates a node `keep` it never frees; the outer loop holds the inner loop's hand-over, so its back edge's token row sees `keep`'s block: `leak` at the outer body's closing brace
// Pre-registered from record 0071 item 12 and own_list_loop_nested_alloc_outer_leak.c (the same row), before any run; one error: `leak` at the outer loop's closing brace (UNSURE: that no second error follows)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    struct node *keep = (struct node *)malloc(sizeof(struct node));
    if (keep == NULL) {
      abort();
    }
    keep->next = NULL;
    keep->value = k;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      struct node *m = NULL;
      consume(m);
      i++;
    }
    k++;
  }  // <- here
}
