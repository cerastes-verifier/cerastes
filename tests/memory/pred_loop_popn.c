// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 9, 10 and 11 (port.md's `stack_popn`, S57 (d)): an instance in a loop invariant (`stack(s)`, the unit at entry and at the back edge), a getter application in it over the instance written before it (`stack_count(s)`, framed, value `(G ? pg : d)`), `cerastes_old_value(stack_count(s))` over a parameter that is never assigned and whose `requires` holds the instance, the leak rows at the back edge (the body calls `stack_pop`, whose `ensures` holds an instance, so both rows stand with exemption `x == s`), `s` as a holder
// Pre-registered from record 0070 item 10, before any run; verifies in both modes: S57 (d)'s `popn` in the emitted style verified once the getters state `0 <= r && r <= INT_MAX` (D1), which this file's getters do; the loop pops `n` times, `stack_count(s) == old - i` through each iteration, the measure `n - i`; `main` pushes three, pops two with the loop and one by hand, disposes the empty stack. UNSURE (not decided by the record): whether the loop's `n` (a parameter used in the loop, not an instance's argument) is refused as a heap-place pointer: the rule reads `n` is an int, so no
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

void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n)
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && 0 <= i && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_push(s, 30);
  stack_popn(s, 2);
  stack_pop(s);
  stack_dispose_empty(s);
  return 0;
}
