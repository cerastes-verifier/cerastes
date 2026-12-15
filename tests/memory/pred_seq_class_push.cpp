// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the class over predicates, a push and a peek): `stack_push` with `stack_values(s) == cerastes::seq<int>(value) + cerastes_old_value(stack_values(s))` under `stack_values(s).size() < INT_MAX` (the `fold` row of `nodes`' clause `node_values(n->next).size() < INT_MAX`), `nodes_nil`, `nodes_cons`, `create_stack`, and `stack_peek` with the result `cerastes_old_value(stack_values(s))[0]` (the operator on the entry value of a class-valued getter application) under `0 < stack_values(s).size()`; the class counterpart of the push and peek of pred_seq_push.c and pred_seq_peek.c
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/pred_seq_class_push_swapped.cpp, pred_seq_class_push_no_bound.cpp, pred_seq_class_peek_empties.cpp). UNSURE: (a) `cerastes_old_value(stack_values(s))[0]` (a member operator called on the old-value cast, an object operand of `eok_indirect`); (b) `cerastes::seq<int>(value) + cerastes_old_value(...)`: a construction and a copy of the old-value lvalue as the operands of `+`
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

CERASTES_PURE cerastes::seq<int> node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes::seq<int>() : cerastes::seq<int>(n->value) + node_values(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && node_values(n->next).size() < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes::seq<int>())
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && node_values(rest).size() < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes::seq<int>(value) + cerastes_old_value(node_values(rest)))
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

CERASTES_PURE cerastes::seq<int> stack_values(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  return cerastes_unfolding(stack(s), node_values(s->head));
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_values(r) == cerastes::seq<int>())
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
    CERASTES_REQUIRES(stack(s) && stack_values(s).size() < INT_MAX)
    CERASTES_ENSURES(stack(s) && stack_values(s) == cerastes::seq<int>(value) + cerastes_old_value(stack_values(s)))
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

int stack_peek(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < stack_values(s).size())
    CERASTES_ENSURES(r, stack(s) && stack_values(s) == cerastes_old_value(stack_values(s)) && r == cerastes_old_value(stack_values(s))[0])
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  CERASTES_FOLD(nodes(head));
  CERASTES_FOLD(stack(s));
  return result;
}
