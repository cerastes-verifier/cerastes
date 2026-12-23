// expect: error null-dereference @ L95
// mode: c23, c++20
// twin: tests/memory/verifast/byref.c
// Pins: `nodes_filter` without `p != NULL` calls a pointer that may be null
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
    CERASTES_ENSURES(r, stack(r) && cerastes_seq_len(stack_values(r)) == 0)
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
    CERASTES_ENSURES(stack(s) && cerastes_seq_len(stack_values(s)) == cerastes_seq_len(cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(stack_values(s)))))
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
    CERASTES_ENSURES(r, stack(s) && cerastes_seq_len(stack_values(s)) == cerastes_seq_len(cerastes_seq_drop(cerastes_old_value(stack_values(s)), 1)))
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

typedef bool int_predicate(int x);

void nodes_filter(struct node **n, int_predicate *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(*n)))
{
  if (*n != NULL) {
    struct node *node = *n;
    CERASTES_UNFOLD(nodes(node));
    bool keep = p((*n)->value);
    if (keep) {
      nodes_filter(&node->next, p);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = (*n)->next;
      free(*n);
      *n = next;
      nodes_filter(n, p);
    }
  }
}

void stack_filter(struct stack *s, int_predicate *p)
    CERASTES_REQUIRES(stack(s) && p != NULL)
    CERASTES_ENSURES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  nodes_filter(&s->head, p);
  CERASTES_FOLD(stack(s));
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    nodes_dispose(next);
    free(n);
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  nodes_dispose(head);
  free(s);
}

bool neq_20(int x)
{
  return x != 20;
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_push(s, 30);
  stack_filter(s, neq_20);
  stack_dispose(s);
  return 0;
}
