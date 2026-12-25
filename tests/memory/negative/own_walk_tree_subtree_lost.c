// expect: error leak @ L29
// mode: c23, c++20
// twin: tests/memory/own_walk_tree_leftmost.c
// Pins: 0077 item 6: after a descent, the other link of the cursor's node is overwritten: the subtree it owned is handed on nowhere
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_mark_leftmost(struct tree *t)
    CERASTES_REQUIRES(t != NULL && (t == NULL || cerastes_owns_block(t)))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  struct tree *c = t;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    struct tree *next = c->left;
    if (next == NULL) {
      break;
    }
    c = next;
  }
  c->right = NULL;
}  // <- here
