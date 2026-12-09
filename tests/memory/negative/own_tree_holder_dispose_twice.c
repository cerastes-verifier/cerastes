// expect: error lifetime @ L35
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_dispose_root.c
// Pins: 0073 item 11 (through a holder: the tree used after the call): `tree_dispose(s->root); tree_dispose(s->root);` the second call reads the leaf again and needs a tree instance the first call consumed: the fold on demand's token row at the second call: one `permission`
// Pre-registered from record 0073 items 11, before any run; one error First-run correction (question 160, approved by the orchestrator): the run reported `lifetime` at the second call ("uses `s->root` after the object it points to may have ended"), not `permission`: the second read of `s->root` after the first call consumed the tree is the use of a pointer after its object ended; one error at the same line, one cause
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void set_clear_twice(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  tree_dispose(s->root);
  tree_dispose(s->root);  // <- here
  s->root = NULL;
}
