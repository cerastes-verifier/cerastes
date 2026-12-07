// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 8 and 12: an emptiness test: `s->head == NULL` read beside the closure's list instance (a cell read, no unfold); `main` keeps its stack empty (a test, then `abort()`, then the release of an empty stack); `stack_pushed_nonempty` hands a non-empty stack to its caller after the test
// Pre-registered from record 0071 items 4, 8 and 12, before any run; verifies in both modes: the call's `ensures` (r != 0) == (s->head == NULL) is all the caller knows about the head after the call, so each caller branches on the result First-run correction (question 160): a call of a function whose contract holds a list instance stands alone (record 0071 item 4, 0069 item 4's rule), so the call is the initializer of a local `e` and the `if` tests `e`.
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

struct stack *stack_pushed_nonempty(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = create_stack();
  stack_push(s, value);
  int e = stack_is_empty(s);
  if (e) {
    abort();
  }
  return s;
}

int main(void)
{
  struct stack *s = create_stack();
  int e = stack_is_empty(s);
  if (!e) {
    abort();
  }
  stack_release_empty(s);
  return 0;
}
