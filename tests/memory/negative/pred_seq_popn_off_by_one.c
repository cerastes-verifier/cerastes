// expect: error invariant-preserved @ L84
// expect: error postcondition @ L90
// mode: c23, c++20
// twin: tests/memory/pred_seq_popn.c
// Pins: 0074 item 8 (an off-by-one in the invariant over an entry value): the invariant keeps `_drop(old, 0)` (the list unchanged) where each pop drops one more; it holds at the entry (`i == 0`) and fails after an iteration; one error, `invariant-preserved` at the invariant | Pre-registered from record 0074 (Part B), before any run: one error: `invariant-preserved` at the invariant line ; corrected after its first run (question 160, test-mutator report 7): `invariant-preserved @ L84` was reported as expected, and a second error, `postcondition` at the function's closing brace (L90): after the loop the invariant `_drop(old, 0)` does not give the `ensures` `_drop(old, n)`; one cause (the off-by-one invariant), two errors, as pred_seq_stack_pop_at_one.c; a second `expect:` line added and the Pins line folded into this one so no line number moves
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
  CERASTES_INVARIANT(stack(s) && 0 <= i && i <= n && stack_values(s) == cerastes_seq_drop(cerastes_old_value(stack_values(s)), 0))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}
