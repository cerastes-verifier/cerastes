// expect: error precondition @ L49
// mode: c23, c++20
// twin: tests/memory/own_list_is_empty.c
// Pins: 0071 item 4: `main` aborts when the stack is empty and then releases it as empty: after the call all it knows is `(r != 0) == (s->head == NULL)`, and `r == 0`
// Pre-registered from record 0071 item 4, before any run; one error: `precondition` at the call of `stack_release_empty` (the head is not null on that branch) First-run correction (question 160): a call of a function whose contract holds a list instance stands alone (record 0071 item 4, 0069 item 4's rule), so the call is the initializer of a local `e` and the `if` tests `e`. The expect line moves from L48 to L49 with the inserted line; the error is the same one.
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

int stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && ((r != 0) == (s->head == NULL)))
{
  return s->head == NULL;
}

int main(void)
{
  struct stack *s = create_stack();
  int e = stack_is_empty(s);
  if (e) {
    abort();
  }
  stack_release_empty(s);  // <- here
  return 0;
}
