// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/own_via_if_and.c
// Pins: 0073 item 18: `||` instead of `&&`: the read runs where the link is null
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int second_positive(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL || n->next->value > 0) {  // <- here
    return 1;
  }
  return 0;
}
