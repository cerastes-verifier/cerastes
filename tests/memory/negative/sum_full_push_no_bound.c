// expect: error fold @ L103
// mode: c23, c++20
// twin: tests/memory/verifast/sum_full.c
// Pins: sum_full.c, 0074 items 3 and 8 (a weakened precondition against a predicate's value clause): `stack_push` without `cerastes_seq_len(stack_values(s)) < INT_MAX` in its `requires`: the `fold` of `nodes(n)` cannot prove `nodes`' clause `cerastes_seq_len(node_values(n->next)) < INT_MAX`; one error, `fold` at that `fold` (VeriFast's unbounded lists need no bound; the clause is the port's price for the `long long` sums, a choice and not a necessity: Audit P's variant of `sum_full.c` bounds only the two sum functions (`<= INT_MAX` in their `requires`), keeps VeriFast's `stack_push` contract and verifies in C23, and in it this twin would not exist); `main`'s two pushes are within the bound
// Pre-registered from record 0074 (Part P), before any run; one error: `fold` at the `CERASTES_FOLD(nodes(n))` line of `stack_push` (as `negative/pred_seq_push_no_bound.c`; UNSURE: that `main`'s calls, whose argument rows now have nothing to prove, add no error)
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

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_values(r) == cerastes_seq_empty(int))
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

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == seq_sum(node_values(n)))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  long long result = 0;
  if (n != NULL) {
    struct node *next = n->next;
    long long tailSum = nodes_get_sum(next);
    result = n->value + tailSum;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

long long stack_get_sum(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)) && r == seq_sum(stack_values(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s))))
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
    CERASTES_REQUIRES(stack(s) && 0 < cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1) && r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0))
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
    CERASTES_REQUIRES(stack(s) && stack_values(s) == cerastes_seq_empty(int))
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
  long long sum = stack_get_sum(s);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int))) == 10);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 20), cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int)))) == 30);
  CERASTES_CHECK(sum == 30);
  int result1 = stack_pop(s);
  CERASTES_CHECK(result1 == 20);
  int result2 = stack_pop(s);
  CERASTES_CHECK(result2 == 10);
  (void)sum;
  (void)result1;
  (void)result2;
  stack_dispose(s);
  return 0;
}
