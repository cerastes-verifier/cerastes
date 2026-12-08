// expect: rejected cerastes-unsupported_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_FOLD(cerastes_owns_block(s->head))`: the argument is a node through a load, not a pointer variable: `unsupported_annotation` at the `fold`
// Pre-registered from record 0071 item 9, before any run; one rejection at the `fold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void fold_load(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  CERASTES_FOLD(cerastes_owns_block(s->head));  // <- here
}
