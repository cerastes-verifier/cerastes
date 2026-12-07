// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (separation rows, Audit A's SF1): a node that `s->head` owns passed to a function whose `requires` holds it both as the list of `s` and as a block site (`both(s, n)`): the separation row at the call ("calls `both` with the list `s->head` owns, but it may share a block with a block site of its `requires`") is the single `permission`
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the call (probe ht3.c: the call at its L21, plus a pair row in the callee's own return, which the callee here avoids by handing back only the stack and freeing `n`); UNSURE: that `free(n)` after `n->next == NULL` verifies in the callee
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  free(n);
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  s->head = n;
  both(s, n);  // <- here
}
