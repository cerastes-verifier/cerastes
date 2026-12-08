// expect: rejected cerastes-unsupported_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_UNFOLD(cerastes_owns_block(s))` over a `struct stack *` (its owning member points to another structure, so it is not a list node): `unsupported_annotation` at the `unfold`
// Pre-registered from record 0071 item 9, before any run; one rejection at the `unfold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void unfold_stack(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  CERASTES_UNFOLD(cerastes_owns_block(s));  // <- here
}
