#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int flags(struct node *n, int a, int b, int c, int d, int e, int f)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = a && n->next->value > 0;
  v = b && n->next->value > 0;
  v = c && n->next->value > 1;
  v = d && n->next->value > 1;
  v = e && n->next->value > 2;
  v = f && n->next->value > 2;
  return v;
}
