#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *n, int x, int y)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (x) v = y && n->next != NULL && n->next->value > 0;
  else v = y > 1 && n->next != NULL && n->next->value > 0;
  if (x > 5) return y && n->next != NULL && n->next->value > 0;
  CERASTES_INVARIANT(n != NULL && (n == NULL || cerastes_owns_block(n)))
  for (int i = 0; i < 3; ++i) v = y && n->next != NULL && n->next->value > 0;
  goto out;
out:
  v = y && n->next != NULL && n->next->value > 0;
  return v;
}
