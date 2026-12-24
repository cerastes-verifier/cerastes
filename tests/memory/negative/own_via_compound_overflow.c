// expect: error overflow @ L19
// mode: c23, c++20
// twin: tests/memory/own_via_compound.c
// Pins: 0073 item 18: the bound of the write through the link removed: the `+=` overflows at the boundary
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `overflow` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void bump_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    n->next->value += 1;  // <- here
  }
}
