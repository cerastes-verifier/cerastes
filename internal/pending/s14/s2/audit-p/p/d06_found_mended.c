#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
bool bump(struct node *h, int key)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == key) {
      p->value = 0;
      break;
    }
    p = p->next;
  }
  return p != NULL;
}
