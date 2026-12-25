#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
bool find(struct node *h, int key, int *out)
    CERASTES_REQUIRES((h == NULL || cerastes_owns_block(h)) && cerastes_owns(*out))
    CERASTES_ENSURES(r, (h == NULL || cerastes_owns_block(h)) && cerastes_owns(*out))
{
  struct node *p = h;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && cerastes_owns(*out))
  while (p != NULL && p->value != key) {
    p = p->next;
  }
  bool found = p != NULL;
  if (p != NULL) {
    *out = p->value;
  }
  return found;
}
