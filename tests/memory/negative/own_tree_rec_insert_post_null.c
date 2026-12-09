// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_insert.c
// Pins: 0073 item 5 (a strengthened postcondition): `tree_insert`'s `r != NULL` beside the instance over the result: the empty-tree arm returns NULL instead of a new leaf, so the comparison fails: one `postcondition` at that return (the instance row holds: a null result is the empty instance)
// Pre-registered from record 0073 item 5, before any run; one error (UNSURE: the line is the `return NULL;`)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_insert(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (t == NULL) {
    return NULL;  // <- here
  }
  if (v < t->value) {
    t->left = tree_insert(t->left, v);
  } else if (v > t->value) {
    t->right = tree_insert(t->right, v);
  }
  return t;
}
