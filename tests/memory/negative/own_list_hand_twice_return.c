// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (separation rows, Audit A's SF1): a node handed over twice at a return, as the list `s->head` owns and as the block site `cerastes_owns_block(n)` of the same clause list: the separation row ("promises the list `s->head` owns, but it may share a block with a block site of the `ensures`") is the single `permission`; the rows stand before the fold on demand, so Silicon's own check never fails first (no `internal`, exit 1)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the closing brace (the return); il-analyst report 7's probe ht1.c reported it at that line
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
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  s->head = n;
}  // <- here
