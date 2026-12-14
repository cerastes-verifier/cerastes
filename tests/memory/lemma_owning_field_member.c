// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 and 18 (Audit L's note 8, ACCEPTED: a deviation the orchestrator records): a lemma whose contract holds the member atom `cerastes_owns(n->value)` of an owning-field node, called where the caller holds the instance (`cerastes_owns_block(n)`): the lemma neither unfolds nor folds, its `requires` is met by the caller's block and its `ensures` returns the member atom, so the caller reads `n->value == 3` afterwards (twin: `negative/lemma_owning_field_member_wrong_return.c`). Not "a lemma over a node predicate cerastes writes"; pinned so that a change of the rule shows
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: verifies in both modes (Audit L's probe l/l07.c verified; the twin l/l10.c failed at the postcondition)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

CERASTES_LEMMA(void ln(struct node *n, int v)
    CERASTES_REQUIRES(n != NULL && cerastes_owns(n->value) && n->value == v)
    CERASTES_ENSURES(n != NULL && cerastes_owns(n->value) && n->value == v)
{
})

int set_value(struct node *n)
    CERASTES_REQUIRES(n != NULL && cerastes_owns_block(n))
    CERASTES_ENSURES(r, n != NULL && cerastes_owns_block(n) && r == 1)
{
  n->value = 3;
  CERASTES_GHOST(ln(n, 3));
  return n->value - 2;
}
