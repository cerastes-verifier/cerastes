// expect: error leak @ L51
// mode: c23, c++20
// twin: tests/memory/own_list_stack.c
// Pins: 0071 items 6 and 12: the consumer's `stack_pop` stores NULL instead of `head->next` and frees the node: the list `head->next` owns (held after the inserted `unfold`) is not the exemption `x == e` of the leaf `s->head` (now NULL): item 12's `leak`, "`stack_pop` may return while it still owns a list of `struct node`, which its `ensures` does not hand back"
// Pre-registered from record 0071 items 6 and 12, before any run; one error: `leak` at the closing brace of `stack_pop` (where negative/own_list_stack_pop_drops_rest.c puts it); the store of NULL has no value row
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
  s->head = NULL;
  free(head);
  return result;
}  // <- here

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}
