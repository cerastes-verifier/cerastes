#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void zero(unsigned char *p, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, k) && 1 <= k)
    CERASTES_ENSURES(cerastes_owns_range(p, k))
{
  p[0] = 0;
}
void f(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *x = n->next;
    zero((unsigned char *)&n->next, (int)sizeof(n->next));
    n = x;
  }
}
