// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (separation rows, Audit A's SF1): the same node handed over twice, the clauses of the contract swapped (the block site of `n` first, then the stack's): the separation row is still the single `permission`, whichever clause comes first
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the closing brace; probe ht2.c
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void hand_twice(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n) && n->next == NULL && cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(n) && cerastes_owns_block(s))
{
  s->head = n;
}  // <- here
