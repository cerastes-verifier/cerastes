// expect: verified
//
// A list over `*n` and two `return`s inside a loop, so two landings and a
// fall-through that ends in the `missing-return` row:
// `scripts/testdata/q76_place/loop_returns.vpr` is this file's emission.
//
#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int seek(struct node **n, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == k) {
      return i;
    }
    if (k < 0) {
      return 3;
    }
    i++;
  }
  return 0;
}
