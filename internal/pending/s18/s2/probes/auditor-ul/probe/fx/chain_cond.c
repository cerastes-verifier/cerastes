#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
int reads(struct node *n, int have, bool flag, struct node *p, int i)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = have && n->next->value > 0;
  v = flag || n->next->value > 0;
  v = p != NULL ? n->next->value : 0;
  v = (have && n->next->value > 0) || (flag && n->next->value < 0);
  if (i > -1 && n->next->next->value > 0) {
    v = 0;
  }
  return v;
}
