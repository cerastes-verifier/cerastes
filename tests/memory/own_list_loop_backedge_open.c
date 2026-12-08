// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 at a back edge (S58 (m) `s58_m_backedge_open.vpr`: verifies, the refold does not break the measure): after `n = next` the body reads the NEW `n->value` under `if (n != NULL)`, so the iteration may end with the new node open (the inserted `unfold`), and the back edge's fold on demand closes it again
// Pre-registered from record 0071 item 8, before any run; verifies in both modes once Part C lands (S58 (m) saw it verify with silicon.md section 6 item 3's refold not observed)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_last_value(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
    if (n != NULL) {
      last = n->value;
    }
  }
  return last;
}

