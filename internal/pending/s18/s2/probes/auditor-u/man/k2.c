#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
/* the same later comparison without the read in front (is it an older alarm?) */
int compare_alone(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = n->next == n;
  return v;
}
int compare_same_statement(struct node *n, struct node *m, int a)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (n->next == NULL) {
    return 0;
  }
  m->value = 1;
  int v = (a && n->next->value > 0) || n->next == m;
  return v;
}
int compare_found(struct node *n, struct node *m, int a)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (n->next == NULL) {
    return 0;
  }
  m->value = 1;
  if (a && n->next->value > 0) {
    a = 2;
  }
  if (n->next != m) {
    a = 3;
  }
  return a;
}
