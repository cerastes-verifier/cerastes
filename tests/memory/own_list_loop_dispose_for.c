// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 10 for a `for` loop (`for` is a `While` form): `for (; n != NULL;)` takes the implied measure like `while`, and the written spelling works on it too; attributes before the `for`
// Pre-registered from record 0071 item 10, before any run; verifies in both modes once Part C lands
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_for(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  for (; n != NULL;) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_dispose_for_written(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  for (; n != NULL;) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

