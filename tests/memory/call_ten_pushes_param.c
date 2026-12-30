// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 items 1 and 3: ten calls over one list rooted at a parameter end, each lend capped by the caller's own share
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}

void ten(struct node **h)
    CERASTES_REQUIRES(cerastes_owns(*h) && nodes(*h) && nodes_count(*h) == 0)
    CERASTES_ENSURES(cerastes_owns(*h) && nodes(*h) && nodes_count(*h) == 10)
{
  push(h, 0);
  push(h, 1);
  push(h, 2);
  push(h, 3);
  push(h, 4);
  push(h, 5);
  push(h, 6);
  push(h, 7);
  push(h, 8);
  push(h, 9);
}
