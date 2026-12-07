// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 12: `stacks_release_two_empty` holds two null list instances at its end (the lists over `a->head` and `b->head`, both null): a null instance holds nothing, so no row counts them and the leak row's `x == null` exempts them; the function's entry is not a call, so no pair row stands
// Pre-registered from record 0071 item 12, before any run; verifies in both modes (a `perm(P(a)) <= write` row, as 0070 item 7 had for a null instance, would fail it)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stacks_release_two_empty(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head == NULL && b->head == NULL)
{
  free(a);
  free(b);
}
