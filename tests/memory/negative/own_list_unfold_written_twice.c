// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9: a second written `CERASTES_UNFOLD` of a node that is already open: the instance is not held any more ("unfolds the list `n` owns, which this function does not hold"): one `permission` at the second `unfold`
// Pre-registered from record 0071 item 9, before any run; one error: `permission` at the second `unfold`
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
  CERASTES_UNFOLD(cerastes_owns_block(n));  // <- here
  int b = n->value;
  if (a != b) {
    abort();
  }
  CERASTES_FOLD(cerastes_owns_block(n));
  int c = n->value;
  return c;
}
