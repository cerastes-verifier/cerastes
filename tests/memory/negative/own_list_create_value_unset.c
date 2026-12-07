// expect: error uninitialized @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8 (hand-over rows over a returned stack): the node's `value` is never written, the stack is returned with `cerastes_owns_block(r)`: the fold on demand's flag row of the head node is the single `uninitialized` at the `return` (kills the result's `d_int` flag row)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; report 8's family B; one error: `uninitialized` at the `return` ("... while `r->head->value` has no value")
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_one(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  s->head = n;
  return s;  // <- here
}
