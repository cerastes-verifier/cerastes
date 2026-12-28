#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int fold_above(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = have != 0;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = o;
  x->value = 1;
  int v = n->value != 0 && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_UNFOLD(cerastes_owns_block(x));
  struct node *rest = x->next;
  free(x);
  CERASTES_INVARIANT(rest == NULL || cerastes_owns_block(rest))
  while (rest != NULL) {
    struct node *q = rest->next;
    free(rest);
    rest = q;
  }
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
