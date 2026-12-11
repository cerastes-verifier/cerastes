// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 5, 8 (the loop version of VeriFast's `popn.c`, entry value in a loop invariant over a sequence-valued getter): invariant `stack(s) && stack_values(s) == _drop(old(stack_values(s)), i)` with `old` over a parameter never assigned whose `requires` holds the instance; the `_drop` row `0 <= i <= len(old)` in the invariant (from `i <= n <= len`); `stack_pop`'s contract `_drop(old, 1)` composed with the invariant
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twin: negative/pred_seq_popn_off_by_one.c). UNSURE: `drop(drop(s, i), 1) == drop(s, i + 1)` is not an obvious consequence of Silicon's sequence axioms; a false alarm there is a tool limit (a lemma, M8), not a test mistake: report it, never change the expectation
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

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && cerastes_seq_len(node_values(rest)) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(rest))))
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

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE cerastes_seq(int) stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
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

void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && (size_t)n <= cerastes_seq_len(stack_values(s)))
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), n))
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && 0 <= i && i <= n && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}
