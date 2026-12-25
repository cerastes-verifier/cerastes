// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5: a `return` in an ordinary loop inside a kept walk, behind the advance: the step in the landing is needed (without it the outer give-back does not fit)
// Written after the mutation lane of Commit 1 (every surviving landing step stood where the cursor had not moved), before this file's first run
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_any_below(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    int v = n->value;
    int i = 0;
    n = n->next;
    CERASTES_INVARIANT(0 <= i && i <= k)
    CERASTES_DECREASES(k - i)
    while (i < k) {
      if (v == i) {
        return true;
      }
      i++;
    }
  }
  return false;
}
