// expect: error uninitialized @ L32
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8 (hand-over rows over a returned stack): the node's `next` is never written: the link's flag row (`uninitialized`) and the nested held row (`permission`) at the `return`, one cause (as own_list_push_next_unset.c, whose `leak` is absent here: the result's `ensures` hands the list back)
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; report 8's family B; two errors at the `return` (`uninitialized` and `permission`), by the shape of own_list_push_next_unset.c but without its `leak` (see the correction) First-run correction (question 160), confirmed by the orchestrator; record 0071 item 12: no `leak` is reported (the first run printed only the extras; the registered `uninitialized` and `permission` matched); record 0071 item 12 decides it: the list of an `ensures` instance over a leaf is exempt from the leak row by the leaf's value, so the list the result owns is not a leak; the expect lines moved by one for the removed line.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_one(int value)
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
  n->value = value;
  s->head = n;
  return s;  // <- here
}
