// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 8: after the walk the function holds the instance over the head again and may dispose the list
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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

int count_then_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  struct node *h = n;
  int k = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k)
  while (n != NULL) {
    if (k < 1000) {
      k++;
    }
    n = n->next;
  }
  nodes_dispose(h);
  return k;
}
