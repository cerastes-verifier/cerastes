// expect: rejected cerastes-unsupported_statement @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6 (home M8): a dereference of a node variable in a `while` condition is refused at the loop, `unsupported_statement`: the inserted `unfold` would have to stand at every test of the condition
// Pre-registered from record 0071 item 6, before any run; one rejection at the `while` line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_leading(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(2 - k)
  while (n != NULL && n->value != 0) {  // <- here
    k = 1;
  }
  return k;
}
