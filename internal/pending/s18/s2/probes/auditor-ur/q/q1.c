#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int by_kept_walk(struct node *o, int have)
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
  int v = have && n->next != NULL && n->next->value > 0;
  free(n);
  struct node *c = o;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = c->value;
    c = c->next;
  }
  return v;
}
int by_loop(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
{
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
  CERASTES_INVARIANT(o == NULL || cerastes_owns_block(o))
  CERASTES_DECREASES(o == NULL || cerastes_owns_block(o))
  while (o != NULL) {
    struct node *next = o->next;
    v = o->value;
    free(o);
    o = next;
  }
  return v;
}
struct node *by_return(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  n->next = o;
  return v ? n : n;
}
