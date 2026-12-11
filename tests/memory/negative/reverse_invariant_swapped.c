// expect: error invariant-preserved @ L100
// mode: c23, c++20
// twin: tests/memory/verifast/reverse.c
// Pins: reverse.c, 0074 items 9 and 10 (S60 (a) `s60_a_reverse_loop_swapped_fail.vpr`): the invariant's operands of `_concat` are swapped (`node_values(m)` before `seq_reverse(node_values(n))`): it holds at the entry (`m` is empty, so both orders give the reverse of the list) and not after an iteration (the node moved to `m` stands at the wrong end of the reversed prefix); one error, `invariant-preserved` at the invariant; the loop's exit gives the same final sequence under either order (the rest is `n` null)
// Pre-registered from record 0074 (Part P), before any run; one error: `invariant-preserved` at the `CERASTES_INVARIANT` line (the entry holds, the back edge does not); the same shape as `negative/pred_seq_stack_reverse_swapped.c`, here inside the whole port (UNSURE: that `main` and the other functions add no error)
#include <cerastes.h>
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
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

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? s : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

void stack_reverse(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(stack(s) && stack_values(s) == seq_reverse(cerastes_old_value(stack_values(s))))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == cerastes_seq_concat(node_values(m), seq_reverse(node_values(n))))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    n->next = m;
    m = n;
    n = next;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_UNFOLD(nodes(n));
  s->head = m;
  CERASTES_FOLD(stack(s));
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
  int result1 = stack_pop(s);
  CERASTES_CHECK(result1 == 20);
  int result2 = stack_pop(s);
  CERASTES_CHECK(result2 == 10);
  (void)result1;
  (void)result2;
  stack_dispose(s);
  return 0;
}
