// expect: error leak @ L74
// expect: error permission @ L75
// mode: c23, c++20
// twin: tests/memory/verifast/push_all.c
// Pins: 0077 item 1 and question 1408: without the clause a walk over a user's predicate is not a kept walk, so the walk drops the nodes it has passed (today's two errors)
// Pre-registered from record 0077 (S14 session 2), before any run on a build with Part F; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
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

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_count(r) == 0)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(stack(s));
  return s;
}

int stack_get_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == stack_count(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(stack_count(s)))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }  // <- brace
  CERASTES_FOLD(stack(s));  // <- fold
  return i;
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

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && stack_count(s) < INT_MAX)
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) + 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(stack(s));
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < stack_count(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  s->head = head->next;
  free(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_count(s) == 0)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  CERASTES_CHECK(head == NULL);
  if (head != NULL) {
    abort();
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}
