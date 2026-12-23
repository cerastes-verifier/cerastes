// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a list held through `*n` (record 0076 item 16) is handed back at a `return` inside a loop (record 0038 "Amended by S12" item 7a), at two such returns and at the fall-through: each place re-establishes it from `*n` as it stands there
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
  [[maybe_unused]] struct node *h = *n;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && *n == h && 0 <= i && i <= 3)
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
