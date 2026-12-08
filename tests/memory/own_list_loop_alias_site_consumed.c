// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the il-analyst's soundness note (il-analyst-c report 1, section 7) and 0071 item 8: the loop's holder `n` ALIASES the node `m` the function holds as a `requires` site (`n = m`): the fold on demand at the loop's entry consumes the site's cells for the list instance over `n` (a real consume of what is held: the site is gone afterwards), the loop frees the whole list, and the function ends with nothing owed: verifies, and each block is freed once
// Pre-registered from the il-analyst-c report 1 section 7, before any run; verifies in both modes once Part C lands (UNSURE: the loop's unit instance and the site's cells are the same node: the fold on demand's rows over `m`'s site; if it fails, the first run names the row and the twin below changes with it)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_dispose_all(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(m))
{
  struct node *n = m;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
