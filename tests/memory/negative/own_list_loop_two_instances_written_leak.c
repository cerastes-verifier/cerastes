// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_loop_two_instances_written.c
// Pins: 0073 item 12 (leaks; the retired own_list_limit_loop_two_empty.c's twin role): the loop disposes `a` and the second loop that disposes `b` is missing: the list `b` owns is still held at the function's end and not handed back: one `leak` at the closing brace (the positive keeps its twin now that item 6 lets two possibly-empty instances stand in one invariant)
// Pre-registered from record 0073 items 6 and 12 (F1: own_list_limit_loop_two_empty.c was this positive's error twin and is retired), before any run; one error (UNSURE: whether the loop's entry or back edge reports anything beside the leak)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void lists_dispose_both(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != NULL && b != NULL)
{
  CERASTES_INVARIANT((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
  CERASTES_DECREASES(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    struct node *next = a->next;
    free(a);
    a = next;
  }
}  // <- here
