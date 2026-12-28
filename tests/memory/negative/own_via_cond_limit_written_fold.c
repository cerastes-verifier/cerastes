// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/own_via_cond_fold_mended.c
// Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): a written `CERASTES_FOLD` of the link's node behind a read under a flag relied on the
// unconditional `unfold`; where the flag is false the node is closed already: `permission` at the fold
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int fold_behind(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(m));  // <- here
  return v;
}
