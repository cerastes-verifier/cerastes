// expect: error leak @ L44
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_alloc.c
// Pins: 0071 items 8 and 12 (audit C: every fold a loop can hold meets a leak row, nested loops included): the outer body also allocates a node `m` it never frees; the outer loop is a predicate loop (it holds the inner list loop), so the token row of its back edge sees `m`'s block: `leak` at the outer body's closing brace
// Pre-registered from record 0071 item 12 and 0070 item 11, before any run; one error: `leak` at the outer loop's closing brace (UNSURE: that no second error follows)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_churn(int k)
    CERASTES_REQUIRES(0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = i;
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    n->value = i;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    i++;
  }  // <- here
}
