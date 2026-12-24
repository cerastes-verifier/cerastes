// expect: error leak @ L31
// mode: c23, c++20
// twin: tests/memory/own_via_switch_loop.c
// Pins: the loop drops the rest of the list after the `switch`
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int count_kind(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, 0 <= r)
{
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->value) {
      case 1:
        c = 1;
        break;
      default:
        break;
    }
    free(n);
    n = NULL;
  }  // <- here
  return c;
}
