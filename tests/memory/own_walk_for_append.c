// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10: the cursor dereferenced in both the condition and the step of one kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_append(struct node *n, struct node *m)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (c = n; c->next != NULL; c = c->next) {
  }
  c->next = m;
}
