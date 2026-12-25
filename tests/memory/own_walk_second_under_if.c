// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 8: a second walk under an `if`, with a cursor of its own: the mended form of the walk that reuses the first one's cursor
// Registered from record 0077 and Audit C (S14), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_find_twice(struct node *h, int more)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == 1) {
      break;
    }
    p = p->next;
  }
  if (more) {
    struct node *q = h;
    CERASTES_INVARIANT(q == NULL || cerastes_owns_block(q))
    while (q != NULL) {
      if (q->value == 2) {
        break;
      }
      q = q->next;
    }
  }
}
