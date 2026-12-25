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
  struct node *q = b;
  CERASTES_INVARIANT(q == NULL || cerastes_owns_block(q))
  while (q != NULL) {
    if (q->value == 2) {
      return 3;
    }
    q = q->next;
  }
  if (p == NULL && k == 1) {
    return 1;
  }
  if (q == NULL) {
    return 2;
  }
  return p != NULL ? 1 : 0;
}
