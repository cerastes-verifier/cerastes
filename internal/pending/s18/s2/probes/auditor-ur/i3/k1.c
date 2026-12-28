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
int pointer_use(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *k = n->next;
  if (k == NULL) {
    return 0;
  }
  struct node *m = k->next;
  CERASTES_FOLD(cerastes_owns_block(k));
  int v = have && n->next->value > 0;
  if (m != NULL) {
    v = 2;
  }
  return v;
}
int fresh_list(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (a == NULL || b == NULL) {
    abort();
  }
  b->next = NULL;
  b->value = 1;
  a->next = b;
  a->value = 2;
  int v = have && a->next->value > 0;
  if (b != NULL && n->next != NULL) {
    v = have && n->next->value > 0;
  }
  nodes_dispose(a);
  return v;
}
int handed_back(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *k = n->next;
  int v = have && k != NULL && n->next->value > 0;
  nodes_dispose(k);
  free(n);
  return v;
}
