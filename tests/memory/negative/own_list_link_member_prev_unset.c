// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_link_member.c
// Pins: 0071 items 1 and 8: the non-owning link `prev` is never written: the fold on demand reads its flag
// Pre-registered from record 0071 items 1 and 8, before any run; one error: `uninitialized` at the closing brace ("… while `n->prev` has no value")
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  struct node *prev;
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
}  // <- here
