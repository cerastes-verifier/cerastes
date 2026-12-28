#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *n, int x)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  switch (x) {
  case 1: {
    v = x && n->next != NULL && n->next->value > 0;
    break; }
  default:
    break;
  }
  return v;
}
