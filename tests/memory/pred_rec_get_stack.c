// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 1, 3, 6 and 8 (VeriFast stack.c with counts, at the size of Part A's programs; the full port is Part C): `nodes_count` as in pred_rec_get_nodes.c, `stack_count(s)` applies `nodes_count` to `s->head` under `stack(s)` (a getter over another predicate's getter: no measure, it does not apply itself), create (`count == 0`), push (the bound in `requires`), pop (`0 < count`), is_empty, dispose of an empty stack, main
// Pre-registered from record 0070 items 1, 3, 6 and 8, before any run; verifies in both modes (S57 (a): `s57_a_stack.vpr` verified the same program in Viper): the counts through every call, the null path of `stack_is_empty` re-folds `nodes(head)`, nothing leaks, `stack_dispose_empty` finds `head == NULL` after `unfold nodes(head)` from `stack_count(s) == 0`. UNSURE: the spelling of the null `fold` (P88 (c))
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

void stack_dispose_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s) && stack_count(s) == 0)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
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
  bool e = stack_is_empty(s);
  CERASTES_CHECK(!e);
  stack_pop(s);
  stack_pop(s);
  bool g = stack_is_empty(s);
  CERASTES_CHECK(g);
  stack_dispose_empty(s);
  (void)e;
  (void)g;
  return 0;
}
