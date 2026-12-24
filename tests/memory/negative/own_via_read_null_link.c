// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: 0073 item 18: the link of the chain may be null (the test of `n->next` removed)
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_value(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n->next->value;  // <- here
}
