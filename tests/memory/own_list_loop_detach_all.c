// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 14 and S59 (l) `node_site_loop`: a node the loop HOLDS (the predicate loop over the list) handed to `node_free` by its block site: the loop detaches the tail first (`n->next = NULL`), then `node_free(n)`, then `n = next`; the call's fold on demand over the loaded leaf `n->next` (null) makes its own empty instance first, so the callee's use of it is not the loop's own null instance (without it, S59 shows a false `termination` at the loop)
// Pre-registered from record 0073 item 14, before any run; verifies in both modes (UNSURE: `n->next = NULL` stores into the leaf of an open node inside a predicate loop; the call's own empty instance is the point)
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

void node_free(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  struct node *next = n->next;
  nodes_dispose(next);
  free(n);
}

void detach_all(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    n->next = NULL;
    node_free(n);
    n = next;
  }
}
