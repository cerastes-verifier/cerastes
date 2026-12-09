// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 12 (leaks, per node predicate): a leaf is made and never handed on, freed or returned: its block's token is still held at the end (the empty instances hold nothing)
// Pre-registered from record 0073 item 12, before any run; one `leak` at the closing brace
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  t->value = value;
  return t;
}

void leaf_forget(void)
{
  struct tree *t = tree_leaf(1);
  (void)t;
}  // <- here
