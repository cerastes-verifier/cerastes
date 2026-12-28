// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, 'Where' (question 1738): a written `CERASTES_UNFOLD` of a node is enough for the condition, with no written `CERASTES_FOLD` anywhere in
// the function; the reads stand directly under a `case` label and in a `switch`'s controlling expression, inside another `switch`
// Without the condition the same program is `permission` at the `CERASTES_UNFOLD`: the link is unset where the flag is false and may be `o`
// Written from the probe of the re-read of Audit U (S18); verifies in both modes
// twin-exempt: it pins only which functions get a condition; the must-fail tests of the condition are the `own_via_cond_*` twins in `negative/`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int unfold_only(struct node *o, int have, int k)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = 0;
  switch (k) {
  case 1:
    v = have && n->next != NULL && n->next->value > 0;
    break;
  default:
    switch ((int)(have && n->next != NULL && n->next->value > 0)) {
    case 1:
      v = 2;
    }
  }
  free(n);
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  return v;
}
