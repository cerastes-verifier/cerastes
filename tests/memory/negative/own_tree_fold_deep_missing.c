// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/own_tree_fold_written_deep.c
// Pins: 0073 items 8 and 9 (a listed limit: more than one node open at a hand-over): the same reader without the written fold of `l`: the return's fold on demand closes `t` one node deep and its nested held row for `t->left` fails: one `permission` at the return
// Pre-registered from record 0073 items 8 and 9 by the pattern of own_list_fold_two_deep_missing.c, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_deep(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  struct tree *ll = l->left;
  if (ll == NULL) {
    CERASTES_FOLD(cerastes_owns_block(l));
    return 1;
  }
  int v = ll->value;
  CERASTES_FOLD(cerastes_owns_block(ll));
  return v;  // <- here
}
