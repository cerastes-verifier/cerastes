// expect: error check @ L141
// mode: c23, c++20
// twin: tests/memory/verifast/popn.c
// Pins: S57 (f) (vacuity), 0070 items 9 and 10: a `CERASTES_CHECK(0 == 1)` after the loop of `stack_popn`, the port's predicate loop with the instance, the getter application and the entry value, must be reported, so the states after the loop are feasible; one error, `check` at the check
// Pre-registered from record 0070 items 9 and 10 (feasibility of the emitted Viper), before any run; one error: `check` at the `CERASTES_CHECK(0 == 1)` line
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

bool stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == (stack_count(s) == 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  bool result = head == NULL;
  CERASTES_FOLD(nodes(head));
  CERASTES_FOLD(stack(s));
  return result;
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) &&
                        (long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    result = nodes_get_sum(next);
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

long long stack_get_sum(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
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

void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n)
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
  CERASTES_CHECK(0 == 1);  // <- here
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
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
