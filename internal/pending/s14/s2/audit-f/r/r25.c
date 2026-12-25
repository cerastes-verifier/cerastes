#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
struct node { struct node *next; int value; };
struct pair { int a; int b; };
int G;
static const int K = 5;
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
CERASTES_PREDICATE bool cell(struct pair *p)
{
  return cerastes_owns_block(p);
}
CERASTES_PURE int cell_a(struct pair *p)
    CERASTES_REQUIRES(cell(p))
{
  return cerastes_unfolding(cell(p), p->a);
}
CERASTES_PURE int nodes_ge(struct node *n, int k)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : (n->value >= k ? 1 : 0));
}
CERASTES_PURE int sq(int x)
{
  return x == 0 ? 0 : 1;
}
int f(struct node *h, int *q, int k, struct pair *pp, const char *s)
    CERASTES_REQUIRES(nodes(h) && 0 <= k)
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  int i = 0;
  
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i && nodes_ge(n, i) >= 0, true)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
