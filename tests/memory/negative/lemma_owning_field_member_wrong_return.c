// expect: error postcondition @ L28
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_owning_field_member.c
// Pins: 0074 items 16 and 18 (the twin of `lemma_owning_field_member.c`, Audit L's note 8): the function returns `n->value - 1` (2, not 1) after the lemma call, so its postcondition `r == 1` fails: one error at the `return`
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one error, category `postcondition` at the marked line, the `return` of `set_value` (the error is at the return, its note at the `ensures`; Audit L's probe l/l10.c had both on one line). The first draft put the marker at the `ensures`; the probe on the current build printed the return's line (question 160)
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
  return n->value - 1;  // <- here
}
