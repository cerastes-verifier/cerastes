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
int peek(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->value))
    CERASTES_ENSURES(r, cerastes_owns(q->value) && r == q->value)
{
  return q->value;
}
void put(int *x, int y)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x))
{
  *x = y;
}
int args(struct node *n, struct node *m, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (m->next == NULL || n->next == NULL) {
    return 0;
  }
  int v = 0;
  v = have ? peek(n->next) : peek(m->next);
  put(&v, have && m->next->value > 0);
  put(&n->value, have ? m->next->value : 0);
  put(&n->next->value, 3);
  put(have ? &n->value : &v, have && m->next->value > 0);
  return have ? m->next->value : n->next->value;
}
int args2(struct node *n, struct node *m, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (m->next == NULL || n->next == NULL) {
    return 0;
  }
  int v = add(n, have);
  v = add(n, have ? 1 : 2);
  return v;
}
