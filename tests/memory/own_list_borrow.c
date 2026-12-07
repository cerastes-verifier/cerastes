// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 5, 8 and 12: the list instance written as a site: `n == NULL || cerastes_owns_block(n)` in a `requires` and an `ensures` over a bare pointer parameter (no atom beside it); the caller passes `s->head` loaded into a local, so the held list over `s->head` is the list over `h`; a null list (`stack_make_lend`) and a non-null one (`stack_push_lend`)
// Pre-registered from record 0071 items 4, 5, 8 and 12, before any run; verifies in both modes: `list_borrow` does not dereference its node (an inserted `unfold` is Part B), hands the instance back, and the exemption of the `ensures` instance is `x == n`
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

void list_borrow(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}

void stack_lend(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  list_borrow(h);
}

struct stack *stack_make_lend(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head != NULL)
{
  struct stack *s = create_stack();
  stack_lend(s);
  stack_push(s, value);
  return s;
}

void stack_push_lend(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, value);
  stack_lend(s);
}
