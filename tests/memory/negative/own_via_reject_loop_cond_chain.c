// expect: rejected cerastes-unsupported_statement @ L21
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: 0073 'Not built': a chain from a node variable in a loop's condition is refused at the loop, as a dereference of the variable is
// Pre-registered from record 0073, Not built (S13), before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int wait_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1 && n->next->value == 0) {  // <- here
    i = 1;
  }
  return i;
}
