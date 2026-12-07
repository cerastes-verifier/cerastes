// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 1, 4, 8 and 12: the list node and the stack header are accepted; `create_stack`'s `ensures` is the block site with the list instance over `r->head`, folded null at the return with no row; `stack_release_empty` takes a null list and frees the header; the null instance left at its end is exempt; `main` keeps its stack empty
// Pre-registered from record 0071 items 1, 4, 8 and 12, before any run; verifies in both modes: the null list at every contract (`create_stack` gives it, `stack_release_empty` takes it, `main` hands one to the other)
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

void stack_release_empty(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
{
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_release_empty(s);
  return 0;
}
