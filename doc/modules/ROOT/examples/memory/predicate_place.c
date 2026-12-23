// expect: verified
// expect: native-ok
// mode: c23, c++20
// Written for record 0076 items 13 to 16 after Part N1's code (test-mutator-e)
// A list filtered through a pointer to its first link: `cerastes_owns(*n) && nodes(*n)`, the measure over `*n`, and a caller that passes `&s->head` of a structure under its own predicate.
// tag::list[]
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
// end::list[]

// tag::filter[]
// Unlinks and frees every node with a negative value; `n` points to the first link.
void drop_negative(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *node = *n;
  if (node != NULL) {
    CERASTES_UNFOLD(nodes(node));
    if (node->value >= 0) {
      drop_negative(&node->next);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = node->next;
      free(node);
      *n = next;
      drop_negative(n);
    }
  }
}
// end::filter[]

// tag::caller[]
struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

void stack_drop_negative(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  drop_negative(&s->head);
  CERASTES_FOLD(stack(s));
}
// end::caller[]

struct node *nodes_push(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

int main(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  CERASTES_FOLD(nodes(NULL));
  int negative = -1;
  struct node *first = nodes_push(NULL, negative);
  s->head = first;
  CERASTES_FOLD(stack(s));
  stack_drop_negative(s);
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  nodes_dispose(head);
  free(s);
  return 0;
}
