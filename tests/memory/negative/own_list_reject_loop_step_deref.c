// expect: rejected cerastes-unsupported_statement @ L25
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6 (home M8): a dereference of a node variable in a `for` step (`p = p->next`) is refused at the loop, `unsupported_statement`
// Pre-registered from record 0071 item 6, before any run; one rejection at the `for` line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_walk(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(2 - k)
  for (struct node *p = s->head; p != NULL; p = p->next) {  // <- here
    k = 1;
  }
  return k;
}
