// expect: rejected cerastes-unsupported_statement @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_stack_pop.c
// Pins: 0071 item 6 (home M8): a dereference of a node variable in a `do` ... `while` condition is refused at the loop, `unsupported_statement` (as own_list_reject_loop_cond_deref.c for a `while`)
// Pre-registered from record 0071 item 6 and edg-backend report 2 (pin 1), before any run; one rejection at the loop; UNSURE whether the line is the `do` or the closing `while` line (the marker is the `do` line)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_leading_do(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(2 - k)
  do {  // <- here
    k = 1;
  } while (n != NULL && n->value != 0);
  return k;
}
