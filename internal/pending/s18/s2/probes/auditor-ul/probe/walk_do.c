// expect: verified
// mode: c23, c++20
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int w_do(struct node *h, int have)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  int v = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  do {
    v = have && c->next != NULL && c->next->value > 0;
    if (!v) break;
    c = c->next;
  } while (c->next != NULL);
  return v;
}

