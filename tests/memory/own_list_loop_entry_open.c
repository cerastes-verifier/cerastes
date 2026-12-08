// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 at a loop's entry (S58 (m) `s58_m_entry_open.vpr`): an `if (n != NULL)` before the loop reads `n->value` (the inserted `unfold` opens the node on that path), so the loop's entry fold on demand closes it one node deep before the unit's rows
// Pre-registered from record 0071 item 8, before any run; verifies in both modes once Part C lands
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int nodes_first_then_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int first = 0;
  if (n != NULL) {
    first = n->value;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return first;
}

