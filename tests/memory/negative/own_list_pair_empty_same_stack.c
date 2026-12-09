// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_list_pair_two_empty_verified.c
// Pins: 0073 item 6 (`a == b` at a call, lists): one stack passed for both sites of a two-site call: the second site's held row fails after the first consumed the block (the pair row is never reached first): one `permission` at the call
// Pre-registered from record 0073 item 6, before any run; one error (UNSURE: as own_list_pair_same_stack.c)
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

void stacks_release_two(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head == NULL && b->head == NULL)
{
  free(a);
  free(b);
}

int main(void)
{
  struct stack *a = create_stack();
  stacks_release_two(a, a);  // <- here
  return 0;
}
