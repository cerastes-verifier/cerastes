// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/own_via_cast.c
// Pins: 0073 item 18: the link of the chain through a cast may be null (the test of `n->next` removed): the read's own null row, so the cast hides no row
// Registered in S13, before any run of this program: 1 error(s): `null-dereference` at the marked line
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
  return ((struct node *)n->next)->value;  // <- here
}
