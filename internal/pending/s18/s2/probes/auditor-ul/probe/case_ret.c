#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *n, int x, int y)
    CERASTES_REQUIRES(n != NULL && n->next != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  switch (x) {
  case 1:
    if (y && n->next->value > 0) return 1;
    return 0;
  case 2:
    return y ? n->next->value : 0;
  default:
    return 0;
  }
}
