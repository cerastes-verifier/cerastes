// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 listed limit and item 6 (Audit B, SF3), the mend: the node variable is assigned in a statement of its own (`struct node *m = n->next;`) and tested in the next (`if (m != NULL && m->value > 0)`), so the reader's `unfold` of `m` stands before the `if`, over the value `m` has then; the written `fold` closes `m` and the return's fold on demand closes `n` one node deep
// Pre-registered from record 0071 item 6 (Audit B, SF3), before any run; verifies in both modes once the assignment is its own statement
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL && m->value > 0) {
    m->value = 0;
  }
  CERASTES_FOLD(cerastes_owns_block(m));
}
