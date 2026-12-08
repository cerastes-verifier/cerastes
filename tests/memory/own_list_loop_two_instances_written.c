// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 10: two list instances in one loop's invariants (the loop disposes `a` and carries `b` along: `b` is a holder, its instance stays folded), no implied measure (it needs exactly one), so the measure is written, over one of them: `CERASTES_DECREASES(a == NULL || cerastes_owns_block(a))`; the pair row `a != b` is strict at the entry and the back edge, so `requires` states both are non-null; the second loop then disposes `b`
// Pre-registered from record 0071 items 8 and 10, before any run; verifies in both modes once Part C lands (UNSURE: that `b`'s instance, never opened in the first loop, is framed through the unit)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void lists_dispose_both(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != NULL && b != NULL)
{
  CERASTES_INVARIANT((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
  CERASTES_DECREASES(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    struct node *next = a->next;
    free(a);
    a = next;
  }
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  while (b != NULL) {
    struct node *next = b->next;
    free(b);
    b = next;
  }
}
