// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 7 and 8: two walks in a row over one list with two cursor variables
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_min_max(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *a = n;
  int lo = 0;
  CERASTES_INVARIANT(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    if (a->value < lo) {
      lo = a->value;
    }
    a = a->next;
  }
  struct node *b = n;
  int hi = 0;
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  while (b != NULL) {
    if (b->value > hi) {
      hi = b->value;
    }
    b = b->next;
  }
  return lo < hi ? 1 : 0;
}
