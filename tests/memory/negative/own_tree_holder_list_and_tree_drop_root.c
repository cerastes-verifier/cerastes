// expect: error leak @ L30
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_list_and_tree.c
// Pins: 0073 items 2 and 12 (the twin of the holder of a list and a tree): `both_drop_root` stores NULL into `root` while the tree it held is still owned: that tree's instance is held and is neither null nor the leaf's value: one `leak` at the closing brace
// Pre-registered from record 0073 items 2 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct both {
  CERASTES_OWNING struct node *items;
  CERASTES_OWNING struct tree *root;
};

void both_drop_root(struct both *b)
    CERASTES_REQUIRES(cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(b))
{
  b->root = NULL;
}  // <- here
