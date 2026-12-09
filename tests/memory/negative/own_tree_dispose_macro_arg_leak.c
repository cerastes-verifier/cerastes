// expect: error leak @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_dispose_macro_arg.c
// Pins: M4.5f5 session 3's item 1 (issue 1a) and 0073 items 11 and 12: the same program without `tree_dispose(t->right)`: the right subtree's instance is held at the end and nothing hands it back: one `leak` at the closing brace; it shows that the call written as a macro argument really disposes the left subtree (the left one is not reported)
// Pre-registered from the item-1 re-read, before any run on the fixed binary; one error, before any run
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

#define ID(x) x

void tree_drop(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  ID(tree_dispose(t->left));
  free(t);
}  // <- here
