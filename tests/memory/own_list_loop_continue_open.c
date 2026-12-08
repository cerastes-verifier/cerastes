// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit B's loop note and 0071 items 6, 8 and 10: a `continue` with a node OPEN (the `if` condition dereferences `n`, the inserted `unfold` opens it): the branch frees the node and advances `n` first, so the back edge (the `continue` jumps to it) folds the new `n` on demand and the measure shrinks
// Pre-registered from record 0071 items 8 and 10 and 0070 audit D (continue met the leak rows), before any run; verifies in both modes (UNSURE: the record does not name `continue`; the back edge's two rows and the measure are checked at the continue's own edge)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void dispose_skipping(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value < 0) {
      struct node *skip = n->next;
      free(n);
      n = skip;
      continue;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
