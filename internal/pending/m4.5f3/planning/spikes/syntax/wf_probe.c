#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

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

// a pure function with a precondition that the argument's C type does not give
CERASTES_PURE long long bound_of(int k)
    CERASTES_REQUIRES(k >= 0)
{
  return 2147483647LL * k;
}

long long nodes_bound(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && r == bound_of(nodes_count(n)))
    CERASTES_DECREASES(nodes_count(n))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    result = nodes_bound(next);
    result += 2147483647LL;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}
