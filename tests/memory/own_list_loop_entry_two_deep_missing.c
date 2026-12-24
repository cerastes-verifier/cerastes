// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 at a loop's entry: `m` is still open when the loop begins and the entry's fold on demand closes it below `n`; no written fold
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

int nodes_second_then_dispose(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  int v = 0;
  if (m != NULL) {
    v = m->value;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return v;
}

