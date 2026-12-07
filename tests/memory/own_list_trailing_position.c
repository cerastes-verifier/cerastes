// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 1 with the attribute in its second position (P74 (b), P89 (a)): `struct node *next CERASTES_OWNING;` and `struct node *head CERASTES_OWNING;`; the same create, push and `stack_make_one` as own_list_push.c
// Pre-registered from record 0071 item 1, before any run; verifies in both modes: both positions of the attribute make the same list node
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next CERASTES_OWNING;
  int value;
};

struct stack {
  struct node *head CERASTES_OWNING;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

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

struct stack *stack_make_one(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = create_stack();
  stack_push(s, value);
  return s;
}
