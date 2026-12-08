// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8, 10 and 12 at a back edge with a WRITTEN INTEGER measure beside a list instance in the invariants (the written measure suppresses the implied one): the loop frees at most `k` nodes and the rest is handed to `nodes_dispose` after it, so the unit's instance at the exit (possibly non-null) is consumed there
// Pre-registered from record 0071 items 8, 10 and 12, before any run; verifies in both modes once Part C lands
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_dispose_upto(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (n != NULL && i < k) {
    struct node *next = n->next;
    free(n);
    n = next;
    i++;
  }
  nodes_dispose(n);
}
