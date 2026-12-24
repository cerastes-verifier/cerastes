// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 at a back edge: the body opens the new `n` and the node after it and the back edge's fold on demand closes both; no written fold
// Verifies since 0073 item 17 (S13); it pinned the one-node limit before (answer 1203)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_poke(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      struct node *k = n->next;
      if (k != NULL) {
        int v = k->value;
        if (v < 0) {
          abort();
        }
      }
    }
  }
}

