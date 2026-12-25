// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7: two walks over two lists whose give-back places are one place (the last statement uses both cursors)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_copy_last(struct node *a, struct node *b)
    CERASTES_REQUIRES(a != NULL && b != NULL && (a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  struct node *p = a;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL)
  for (;;) {
    struct node *next = p->next;
    if (next == NULL) {
      break;
    }
    p = next;
  }
  struct node *q = b;
  CERASTES_INVARIANT((q == NULL || cerastes_owns_block(q)) && q != NULL)
  for (;;) {
    struct node *next = q->next;
    if (next == NULL) {
      break;
    }
    q = next;
  }
  p->value = q->value;
}
