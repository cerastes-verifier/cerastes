#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int rec(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_DECREASES(o == NULL || cerastes_owns_block(o))
{
  struct node *t = o->next;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  free(n);
  if (t != NULL) {
    v = rec(t, have);
  }
  return v;
}
int in_loop(struct node *o, int have)
    CERASTES_REQUIRES(o == NULL || cerastes_owns_block(o))
{
  int s = 0;
  CERASTES_INVARIANT(o == NULL || cerastes_owns_block(o))
  CERASTES_DECREASES(o == NULL || cerastes_owns_block(o))
  while (o != NULL) {
    struct node *t = o->next;
    o->value = 4;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = have && n->next != NULL && n->next->value > 0;
    free(n);
    free(o);
    s = v;
    o = t;
  }
  return s;
}
