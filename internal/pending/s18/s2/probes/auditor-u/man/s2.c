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
/* right programs: termination, exits, hand-overs behind the statement */
int recurse(struct node *n, int have)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return 0;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  int w = recurse(n->next, have);
  return v || w;
}
int recurse_two(struct node *n, int have)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL || n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next;
  int w = recurse_two(m->next, have);
  return v || w;
}
int loop_two(struct node *n, int have)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    v = have && n->next != NULL && n->next->value > 0;
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL && n->next == NULL && have) {
      have = 0;
    }
  }
  return v;
}
int cut(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next;
  n->next = m->next;
  free(m);
  return v;
}
int free_leaf(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (n->next->next == NULL) {
    free(n->next);
    n->next = NULL;
    return v;
  }
  nodes_dispose(n->next);
  n->next = NULL;
  return v;
}
int deep(struct node *n, int a, int b)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL || n->next->next == NULL || n->next->next->next == NULL) {
    return 0;
  }
  int v = (a && n->next->value > 0) + (b && n->next->next->next->value > 0);
  struct node *d = n->next->next->next;
  nodes_dispose(d);
  n->next->next->next = NULL;
  v = (a && n->next->value > 0) || (b && n->next->next->value > 1);
  return v;
}
