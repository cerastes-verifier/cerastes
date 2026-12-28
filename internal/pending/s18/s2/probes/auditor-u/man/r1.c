#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
int look(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n != NULL ? n->value : 0;
}
int later_uses(struct node *o, struct node *q, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES((q == NULL || cerastes_owns_block(q)) && q != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, q == NULL || cerastes_owns_block(q))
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
  v = have && n->next != NULL && n->next->value > 1;
  if (v == 0) {
    o->value = 3;
  }
  v = look(o);
  v = look(q);
  free(n);
  struct node *c = o;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = c->value;
    c = c->next;
  }
  if (o->next != NULL && o->next->value > 0) {
    v = 1;
  }
  return v;
}
int moved(struct node *o, int have)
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
  int v = have ? (n->next != NULL ? n->next->value : 1) : 0;
  n->next = o;
  nodes_dispose(n);
  return v;
}
