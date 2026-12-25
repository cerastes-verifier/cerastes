// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7: a second walk with the SAME cursor variable (`p = h;`): the first walk gives the list back before the statement that assigns the cursor without reading it
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_min_max(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  int lo = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value < lo) {
      lo = p->value;
    }
    p = p->next;
  }
  p = h;
  int hi = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value > hi) {
      hi = p->value;
    }
    p = p->next;
  }
  return lo < hi ? 1 : 0;
}
