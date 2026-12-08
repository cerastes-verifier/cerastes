// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_alias.c
// Pins: 0071 listed limit "a dereference that item 6 does not name" (pin, home M8; DECISION O2): a pointer expression that is not a bare variable, `(c ? n : m)->value`, gets no inserted `unfold` and fails closed with the ordinary `permission` error at the read (a local, `struct node *k = c ? n : m; k->value`, mends it)
// Pre-registered from record 0071 item 6 and its listed limits and DECISION O2, before any run; one error: `permission` at the read
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_pick(struct stack *s, int c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = s->head;
  int v = (c ? n : m)->value;  // <- here
  return v;
}
