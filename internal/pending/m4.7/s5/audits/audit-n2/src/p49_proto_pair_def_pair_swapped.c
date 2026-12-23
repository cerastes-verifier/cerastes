// probe 47_proto_pair_def_pair_again want=?
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
CERASTES_PREDICATE bool other(struct node *n);
CERASTES_PREDICATE bool other(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && other(n->next));
}

struct node *f(struct node **n, struct node **m, struct node *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n));

struct node *f(struct node **m, struct node **n, struct node *p)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n; (void)m; (void)p;
  return NULL;
}
