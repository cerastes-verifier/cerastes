#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int unfold_only(struct node *o, int have, int k)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = 0;
  switch (k) {
  case 1:
    v = have && n->next != NULL && n->next->value > 0;
    break;
  default:
    switch (have && n->next != NULL && n->next->value > 0) {
    case 1:
      v = 2;
    }
  }
  free(n);
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  return v;
}
