// expect: rejected cerastes-unsupported_expression @ L44
// mode: c23, c++20
// twin: tests/memory/pred_arg_owning.c
// Pins: record 0076 item 20, "The other side of that order" (Re-read A2, should-fix 1): the tree argument is itself a read (`b->plain`) and the callee takes it as non-null: the call's `unfold` would stand before the local that the reader makes for it, and `check.cpp` refuses the program (fail closed, M8). Written with that local by hand, the program is `verified`
// Written at session 6 after Part A's code (Re-read A2): not a pre-registered one
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct box {
  struct tree *plain;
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

void tree_tag(struct tree *t, int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  t->value = v > 100 ? 100 : v;
}

void tag_through(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->plain = t;
  tree_tag(b->plain, 3);  // <- here
  free(b);
  tree_dispose(t);
}
