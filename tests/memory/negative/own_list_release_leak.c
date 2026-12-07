// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 12: `stack_release` frees the header and drops whatever list it owned: the block site's closure gave a list instance over `s->head`, which the function neither frees nor hands back
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the closing brace of `stack_release` ("`stack_release` may return while it still owns a list of `struct node`, which its `ensures` does not hand back"); `main` calls it on an empty stack, which is fine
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

void stack_release(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  free(s);
}  // <- here

int main(void)
{
  struct stack *s = create_stack();
  stack_release(s);
  return 0;
}
