// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0070: a recursive predicate that is true of the empty list, unfolded by a function that reads the head's value only behind its own null test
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

int first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  int v = 0;
  if (n != NULL) {
    v = n->value;
  }
  CERASTES_FOLD(nodes(n));
  return v;
}
