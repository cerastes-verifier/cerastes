// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 8 and 9 (the sibling row): a new node `p` gets the two distinct trees `l` and `rr` as children and is folded by a written `CERASTES_FOLD(cerastes_owns_block(p))`: the sibling row `p->left == null || p->left != p->right` holds (two held instances of one predicate are distinct), then `t->left = p` and the return's fold on demand
// Pre-registered from record 0073 items 7 and 8, before any run; verifies in both modes (UNSURE: `t->left != NULL` is read after the inserted unfold of `t`, and `abort()` ends that path)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_graft(struct tree *t, struct tree *l, struct tree *rr)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL && (l == NULL || cerastes_owns_block(l)) && l != NULL && (rr == NULL || cerastes_owns_block(rr)) && rr != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL) {
    abort();
  }
  struct tree *p = (struct tree *)malloc(sizeof(struct tree));
  if (p == NULL) {
    abort();
  }
  p->left = l;
  p->right = rr;
  p->value = 0;
  CERASTES_FOLD(cerastes_owns_block(p));
  t->left = p;
}
