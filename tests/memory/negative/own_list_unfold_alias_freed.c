// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_alias.c
// Pins: 0071 item 6, the guard cannot skip an `unfold` and then verify: `a` and `b` are one node, which `free(a)` frees; `b->value` finds neither its cell nor its instance (the guard is false) and is the ordinary `permission` error
// Pre-registered from record 0071 item 6, before any run; one error: `permission` at the read through `b`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_alias(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *a = s->head;
  struct node *b = s->head;
  s->head = a->next;
  free(a);
  int y = b->value;  // <- here
  return y;
}
