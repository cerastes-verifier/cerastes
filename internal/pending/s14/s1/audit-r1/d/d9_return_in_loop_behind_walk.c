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
    if (p->value == 1) {
      break;
    }
    p = p->next;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == k) {
      return 6;
    }
    i++;
  }
  if (p != NULL) {
    k = 9;
  }
  return 0;
}
