// expect: error permission @ L42
// mode: c23, c++20
// A search, then a push inside the `if` that still reads the walking pointer: the list is lent there.
// Derived from lists_owning_stack.c.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}

// tag::add[]
void stack_add_missing(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL && n->value != value) {
    n = n->next;
  }
  if (n == NULL) {
    stack_push(s, value);
  }
}
// end::add[]
// end::source[]
