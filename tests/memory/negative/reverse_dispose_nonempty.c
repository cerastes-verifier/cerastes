// expect: error check @ L121
// mode: c23, c++20
// twin: tests/memory/verifast/reverse.c
// Pins: reverse.c, 0074 item 8 (a weakened precondition over an entry value): `stack_dispose` without `stack_values(s) == cerastes_seq_empty(int)` in its `requires` (VeriFast's `stack(stack, ints_nil)`): the head of a stack of unknown content may be non-null, so the `check` that `head` is null after `unfold nodes(head)` fails; one error, `check` at that line (the `if` and `free(s)` after it verify under the failed check, and `main` passes a stack it has emptied)
// Pre-registered from record 0074 (Part P), before any run; one error: `check` at `CERASTES_CHECK(head == NULL)` in `stack_dispose` (as `negative/stack_dispose_nonempty.c` for the count; UNSURE: that the failed check is the only error, i.e. that the `if` branch with `abort()` and the `free(s)` raise no leak under it)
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
  CERASTES_INVARIANT(nodes(n) && nodes(m) && seq_reverse(cerastes_old_value(stack_values(s))) == cerastes_seq_concat(seq_reverse(node_values(n)), node_values(m)))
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
    CERASTES_REQUIRES(stack(s))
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
