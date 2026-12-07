// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 7, 8 and 12: `stack_push` (the consumer's): `n->next = s->head` passes the value rule by its second disjunct (the function holds the list `s->head` owns), `s->head = n` by its first (the block `malloc` gave); at the end the list over `s->head` is folded on demand one node deep over the old list; the exemption of the leak row is the leaf's value; `stack_make_one` hands the stack to its caller; `stack_push_two` calls the pushed list again (a held list at a call)
// Pre-registered from record 0071 items 4, 7, 8 and 12, before any run; verifies in both modes; null list (the first push of `stack_make_one`) and non-null list (`stack_push_two`'s second push) at the contract
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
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

void stack_push_two(struct stack *s, int a, int b)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  stack_push(s, a);
  stack_push(s, b);
}
