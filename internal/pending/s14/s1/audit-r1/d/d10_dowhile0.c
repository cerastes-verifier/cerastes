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
  int r = 0;
  do {
  struct node *p = a;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == 1) {
      break;
    }
    p = p->next;
  }
    if (p == NULL) {
      break;
    }
    if (p->value == 3) {
      return 7;
    }
    r = 1;
  } while (0);
  return r;
}
