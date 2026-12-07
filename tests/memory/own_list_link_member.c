// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 1: a list node may hold another member a read predicate's pointee may hold: here a non-owning link `prev` to its own structure; the list predicate's block atom writes it as a pointer leaf, `stack_push` sets it, the fold on demand reads its flag
// Pre-registered from record 0071 item 1, before any run; verifies in both modes (one owning member, `next`; `prev` is a plain pointer to a structure: 0070 item 1's link)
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
  n->prev = NULL;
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
