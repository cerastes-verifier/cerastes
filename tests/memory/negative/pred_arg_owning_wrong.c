// expect: error precondition @ L51
// mode: c23, c++20
// twin: tests/memory/pred_arg_owning.c
// Pins: record 0076 item 20: the value the callee gets is the one the node holds: a node set to 4 breaks `v == 3`
// Written at session 6 after Part A's code (Audit A): not a pre-registered one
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

void tree_set(struct tree *t, int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == v)
{
  t->value = v;
}

void tree_expect([[maybe_unused]] struct tree *t, [[maybe_unused]] int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t) && v == 3)
    CERASTES_ENSURES(cerastes_owns_block(t))
{
}

void read_through_a_plain_member(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  tree_set(t, 4);
  b->plain = t;
  tree_expect(t, b->plain->value);  // <- here
  free(b);
  tree_dispose(t);
}
