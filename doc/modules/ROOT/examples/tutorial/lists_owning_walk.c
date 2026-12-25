// expect: verified
// expect: native-ok
// mode: c23, c++20
// The stack of lists_owning_stack.c with two walks that keep the list: a search, and a walk to the last node that links a list behind it.
// Derived from lists_owning_stack.c.
// tag::source[]
#include <cerastes.h>
#include <stdbool.h>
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

// tag::contains[]
bool stack_contains(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == value) {
      return true;
    }
    n = n->next;
  }
  return false;
}
// end::contains[]

// tag::append[]
struct node *list_append(struct node *list, struct node *tail)
    CERASTES_REQUIRES((list == NULL || cerastes_owns_block(list)) && (tail == NULL || cerastes_owns_block(tail)))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  if (list == NULL) {
    return tail;
  }
  struct node *n = list;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  while (n->next != NULL) {
    n = n->next;
  }
  n->next = tail;
  return list;
}
// end::append[]

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  struct node *tail = (struct node *)malloc(sizeof(struct node));
  if (tail == NULL) {
    abort();
  }
  tail->next = NULL;
  tail->value = 5;
  s->head = list_append(s->head, tail);
  stack_contains(s, 5);
  stack_dispose(s);
  return 0;
}
// end::source[]
