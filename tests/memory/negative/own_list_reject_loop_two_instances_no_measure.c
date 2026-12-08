// expect: rejected cerastes-missing_decreases @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_loop_two_instances_written.c
// Pins: 0071 item 10 ('exactly one list instance'): two list instances in the invariants and no `decreases`: the measure is not implied; today's `missing_decreases` at the loop keyword (its text "write `CERASTES_DECREASES(...)`" stays right: the written form names one of the two)
// Pre-registered from record 0071 item 10, before any run; one rejection: `missing_decreases` at the first loop's `while` (UNSURE: that the second loop, which holds one instance, adds nothing)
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
  while (a != NULL) {  // <- here
    struct node *next = a->next;
    free(a);
    a = next;
  }
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  while (b != NULL) {
    struct node *next = b->next;
    free(b);
    b = next;
  }
}
