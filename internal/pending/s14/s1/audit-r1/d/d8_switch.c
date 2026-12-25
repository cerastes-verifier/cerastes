#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  struct node *p = a;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    switch (p->value) {
    case 1:
      return 1;
    case 2:
      break;
    default:
      k = 0;
      break;
    }
    p = p->next;
  }
  switch (k) {
  case 1:
    if (p == NULL) {
      break;
    }
    return 4;
  default:
    break;
  }
  return 0;
}
