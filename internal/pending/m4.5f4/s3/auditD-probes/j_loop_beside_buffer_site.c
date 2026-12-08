#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct buf {
  CERASTES_OWNING int *data;
  int n;
};

void f(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(b))
{
  struct node *n = NULL;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
