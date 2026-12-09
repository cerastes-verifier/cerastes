// expect: error permission @ L33
// expect: error termination @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 10 ("a second call on a subtree a first call consumed", S59 (r) `tree_twice`): `l = t->left; f(l); f(l);` the second call is on a subtree the first consumed: the fold on demand's token row (`permission`) and `termination` (the fold makes a new unit that the measure's nested fact does not reach) at the one call: one cause, two errors at one line
// Pre-registered from record 0073 item 10, before any run; two errors at one line (UNSURE: the order and the text do not matter, the harness compares the multiset)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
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

void tree_twice(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    struct tree *l = t->left;
    tree_twice(l);
    tree_twice(l);  // <- here
    tree_dispose(t->right);
    free(t);
  }
}
