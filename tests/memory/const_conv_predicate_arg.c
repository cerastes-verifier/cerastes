// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: a cast that drops `const` as the argument of a predicate instance and of its getter, in a contract
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe d01, with the getter in the contract too), before this file was first run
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

void touch(const struct node *n)
    CERASTES_REQUIRES(nodes((struct node *)n) && nodes_count((struct node *)n) == 0)
    CERASTES_ENSURES(nodes((struct node *)n) && nodes_count((struct node *)n) == 0)
{
  (void)n;
}
