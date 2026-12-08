// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/own_list_loop_handover_null.c
// Pins: 0071 item 8 'Loops' (Audit CL B1), the hand-over's `requires` row: the loop frees `m`, a node it just allocated, and then hands it to `consume`, whose `requires` is the list instance `n == NULL || cerastes_owns_block(n)`: `m` is not null and its block is gone, so the call's `requires` fails: `permission` at the call (the hand-over of the positive, `m` NULL, is the null instance and holds)
// Pre-registered from record 0071 item 8, before any run; one error: `permission` at `consume(m)` (UNSURE: the category of a failed list `requires` at a call, as own_list_hand_twice_call's `permission`; and that the loop as a predicate loop adds no second error)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    free(m);
    consume(m);  // <- here
    i++;
  }
}
