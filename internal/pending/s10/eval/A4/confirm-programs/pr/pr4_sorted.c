#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 2147483647 : n->value);
}
// sorted: a relation between this node's value and the next one's
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->value <= head(n->next));
}
struct node *push_bad(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  return m;
}
int main(void)
{
  return 0;
}
