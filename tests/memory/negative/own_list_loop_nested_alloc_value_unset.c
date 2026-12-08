// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_alloc.c
// Pins: 0071 item 8 at the inner loop's entry (question 563's nested row): the node's `value` is never stored: the entry's fold on demand finds the cell unset: `uninitialized` at the inner invariant clause ("... while `n->value` has no value"; FIRST-RUN CORRECTION, question 160, the orchestrator's decision: the first draft said `permission`, the run reports the category `uninitialized` at that line)
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at the inner invariant line (UNSURE: the clause line)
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
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))  // <- here
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    i++;
  }
}
