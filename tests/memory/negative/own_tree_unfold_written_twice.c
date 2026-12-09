// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_written.c
// Pins: 0073 item 9: a second written `CERASTES_UNFOLD` of a node that is already open: the instance is no longer held: one `permission` at the second `unfold` ("unfolds the tree `l` owns, which this function does not hold")
// Pre-registered from record 0073 item 9 by the pattern of own_list_unfold_written_twice.c, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_peek_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(l));
  CERASTES_UNFOLD(cerastes_owns_block(l));  // <- here
  int a = l->value;
  CERASTES_FOLD(cerastes_owns_block(l));
  return a;
}
