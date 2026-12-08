// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 6, 8 and 12 (the consumer's `stack_pop`, port.md): before `int result = head->value;` the reader inserts the `unfold` of the list `head` owns (item 6); the guard's cell test keeps the later dereferences (`head->next`, `free(head)`) from opening anything; `s->head = head->next` passes the value rule by its second disjunct (the nested list is held, item 7); `free(head)` finds the block whole; the `return` needs no fold; `stack_push_pop` pushes (so `s->head != NULL`, push's `ensures`) and pops
// Pre-registered from record 0071 items 6 and 7 and port.md, before any run; verifies in both modes once Part B builds item 6 (until then `head->value` is the `permission` error at the read)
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

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = s->head;
  int result = head->value;
  s->head = head->next;
  free(head);
  return result;
}

void stack_push_pop(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  stack_push(s, value);
  stack_pop(s);
}
