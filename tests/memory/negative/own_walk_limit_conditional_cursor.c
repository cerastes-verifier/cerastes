// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_walk_tree_search.c
// Pins: 0077 'Not built' (M8): the cursor assigned by a conditional expression is no kept walk (write `if` and `else`)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_descend(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    t = v < t->value ? t->left : t->right;
  }  // <- here
}
