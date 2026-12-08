// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 8 and 10 nested: the outer loop's invariant holds the list instance over `n` beside integer conjuncts, the inner loop disposes it; the outer's measure is the WRITTEN integer `k - i` (a written `decreases` suppresses the implied one), the inner's is implied; the null instance the inner loop leaves is the outer's at its back edge
// Pre-registered from record 0071 items 8 and 10, before any run; verifies in both modes once Part C lands (UNSURE: the same variable `n` a holder of both loops)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_k(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    i++;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *rest = n->next;
    free(n);
    n = rest;
  }
}
