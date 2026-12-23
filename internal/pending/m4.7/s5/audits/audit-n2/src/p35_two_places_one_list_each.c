// probe 35_two_places_one_list_each want=R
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
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m))
{
  (void)n; (void)m; (void)p;
  return NULL;
}
