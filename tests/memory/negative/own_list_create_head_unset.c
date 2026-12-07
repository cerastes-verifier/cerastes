// expect: error uninitialized @ L27
// expect: error permission @ L27
// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8 (hand-over rows over a returned stack): the stack's `head` is never written: the head cell's flag row is the single `uninitialized` at the `return`
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; report 8's family B; one error: `uninitialized` at the `return` First-run correction (question 160), confirmed by the orchestrator; record 0071 item 4 (an unset or unheld leaf also fails its separation row): the build reports the registered `uninitialized` AND two `permission` errors at the `return`: the separation row ("promises the list `r->head` owns on return, but it may share a block with a block site of the `ensures`", the unset head being an indeterminate pointer) and the hand-over row ("returns without owning the whole allocation `r->head` points to"); one cause; the expect lines moved by two for the added lines.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_none(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  return s;  // <- here
}
