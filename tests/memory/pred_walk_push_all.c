// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 5 to 8: a walk to the last node with a `break` and the node folded first, then a write into it and a fold, the list given back behind that statement; `stack_push_all` of `push_all.c`
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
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

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE int stack_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));
}

void stack_push_all(struct stack *s, struct stack *other)
    CERASTES_REQUIRES(stack(s) && stack(other) && (long long)stack_count(s) + (long long)stack_count(other) <= INT_MAX)
    CERASTES_ENSURES(stack(s) && (long long)stack_count(s) == (long long)cerastes_old_value(stack_count(other)) + (long long)cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  CERASTES_UNFOLD(stack(other));
  struct node *head0 = other->head;
  free(other);
  struct node *n = head0;
  if (n != NULL) {
    int k = 0;
    CERASTES_INVARIANT(nodes(n) && n != NULL && 0 <= k && k <= INT_MAX - nodes_count(n) && k + nodes_count(n) == cerastes_old_value(stack_count(other)))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - k, cerastes_whole(nodes_count(n)) == k + nodes_count(n))
    for (;;) {
      CERASTES_UNFOLD(nodes(n));
      struct node *next = n->next;
      if (next == NULL) {
        CERASTES_UNFOLD(nodes(next));
        break;
      }
      n = next;
      k++;
    }
    (void)k;
    n->next = s->head;
    CERASTES_FOLD(nodes(n));
    s->head = head0;
  } else {
    CERASTES_UNFOLD(nodes(n));
  }
  CERASTES_FOLD(stack(s));
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

struct stack *stack_new(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, stack(r) && stack_count(r) == cerastes_old_value(nodes_count(head)))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = head;
  CERASTES_FOLD(stack(s));
  return s;
}

void stack_free(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  nodes_free_all(s->head);
  free(s);
}

int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *a1 = nodes_cons(a, 1);
  struct stack *s = stack_new(a1);
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  struct node *b1 = nodes_cons(b, 2);
  struct node *b2 = nodes_cons(b1, 3);
  struct stack *t = stack_new(b2);
  stack_push_all(s, t);
  CERASTES_CHECK(stack_count(s) == 3);
  stack_free(s);
  return 0;
}
