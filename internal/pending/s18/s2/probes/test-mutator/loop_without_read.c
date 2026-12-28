#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int no_written_fold_loop(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have;
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  while (i < 3) {
    i++;
  }
  return v;
}
