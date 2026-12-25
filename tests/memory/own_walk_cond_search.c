// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10: a search whose condition reads the cursor behind a null test (`n != NULL && n->value != key`)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_has(struct node *n, int key)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL && c->value != key) {
    c = c->next;
  }
  return c != NULL;
}
