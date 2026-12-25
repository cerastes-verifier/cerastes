// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10: the cursor dereferenced in a kept walk's `for` step (`p = p->next`)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_len(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, (h == NULL || cerastes_owns_block(h)) && 0 <= r)
{
  int k = 0;
  struct node *p;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && 0 <= k)
  for (p = h; p != NULL; p = p->next) {
    if (k < 1000) {
      k++;
    }
  }
  return k;
}
