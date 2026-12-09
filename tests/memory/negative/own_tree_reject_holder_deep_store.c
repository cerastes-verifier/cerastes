// expect: rejected cerastes-unsupported_expression @ L40
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_store_new.c
// Pins: 0073 item 11 "Through a holder" (home M8): the store `a->s->root = tree_new(1)` through a holder reached through another member (`a->s`): refused at the call, naming M8; `s->root = tree_new(v)` on a parameter `s` is item 11's and verifies
// Pre-registered from record 0073 items 11, before any run; one rejection (the tag by analogy with own_tree_reject_store_target_deep.c, the line of the call)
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

struct tree *tree_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = v;
  return n;
}
struct outer {
  struct set *s;
};

void outer_fill(struct outer *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a))
{
  a->s->root = tree_new(1);  // <- here
}
