#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
typedef int peek_fn(struct node *q);
int peek(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->value))
    CERASTES_ENSURES(r, cerastes_owns(q->value))
{
  return q->value;
}
int by_pointer(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  peek_fn *fp = peek;
  int v = have && n->next->value > 0;
  v = fp(n->next);
  return v;
}
int by_pointer_under(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  peek_fn *fp = peek;
  int v = have ? fp(n->next) : 0;
  return v;
}
