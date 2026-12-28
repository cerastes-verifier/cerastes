#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int freed_link(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 2;
  n->next = m;
  n->value = have != 0;
  if (!have) {
    free(m);
  }
  struct node *q = (struct node *)malloc(sizeof(struct node));
  if (q == NULL) {
    abort();
  }
  q->next = NULL;
  q->value = 7;
  CERASTES_FOLD(cerastes_owns_block(q));
  CERASTES_UNFOLD(cerastes_owns_block(q));
  int v = n->value != 0 && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(q));
  CERASTES_UNFOLD(cerastes_owns_block(q));
  o->value = q->value;
  free(q);
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
