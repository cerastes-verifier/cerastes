// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5 (cold read, finding 6): a walk that stores a fresh, written record into each passed node's NULL payload
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int x;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct record *rec;
};

void nodes_fill(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->rec == NULL) {
      struct record *r = (struct record *)malloc(sizeof(struct record));
      if (r == NULL) {
        abort();
      }
      r->x = 0;
      n->rec = r;
    }
    n = n->next;
  }
}
