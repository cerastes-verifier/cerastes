// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0070: `nodes(a) && nodes(b)` of two lists that may both be empty, and a divisor that is not zero in any case
// Pre-registered (M4.8 session 2), before this file's first run: verified in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int both_empty(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int d = a == NULL && b == NULL ? 2 : 1;
  return 1 / d;
}
