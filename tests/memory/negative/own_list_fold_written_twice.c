// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9: a second written `CERASTES_FOLD` of a node that is already folded: the block's cells are no longer held (the fold's token and leaf rows): one `permission` at the second `fold`
// Pre-registered from record 0071 item 9, before any run; one error: `permission` at the second `fold` (the token row comes before the flag rows)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_peek(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_UNFOLD(cerastes_owns_block(n));
  int a = n->value;
  int b = n->value;
  if (a != b) {
    abort();
  }
  CERASTES_FOLD(cerastes_owns_block(n));
  CERASTES_FOLD(cerastes_owns_block(n));  // <- here
  int c = n->value;
  return c;
}
