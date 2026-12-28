// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, the ways out of its listed limit on a written `CERASTES_FOLD` behind a read under a flag: no written fold (cerastes folds on demand),
// or the fold under an `if` with the same condition, with the read inside it or in front of it
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; verifies in both modes
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int no_written_fold(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = have && n->next->value > 0;
  return v;
}

int fold_under_the_same_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = 0;
  if (have) {
    v = n->next->value > 0;
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  return v;
}

int fold_alone_under_an_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (have) {
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  return v;
}
