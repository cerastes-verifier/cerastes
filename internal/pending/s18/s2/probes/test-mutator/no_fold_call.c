#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void touch(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
}

int no_written_fold_call(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = NULL;
  x->value = 1;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_UNFOLD(cerastes_owns_block(x));
  free(x);
  int v = have && n->next->value > 0;
  touch(n);
  return v;
}
