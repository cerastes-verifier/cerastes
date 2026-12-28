#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

int add(struct node *n, int x)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  n->value = x;
  return x;
}
int beside(struct node *n, struct node *m, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (m->next == NULL) {
    return 0;
  }
  int v = add(n, have && m->next->value > 0);
  add(n, have ? m->next->value : 0);
  return add(n, have || m->next->value > 0);
}
