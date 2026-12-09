// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_dispose_root.c
// Pins: 0073 item 11 "Through a holder" (home M8): a holder reached through ANOTHER member, `a->s->root` (`a` a block site, `s` a plain pointer member to a set): the argument is refused at the call, naming M8 (decision 0069 item 4); the same call on a parameter `s` is item 11's and verifies
// Pre-registered from record 0073 items 11, before any run; one rejection (the tag by analogy with own_tree_reject_store_target_deep.c; the first run may correct it, with the reason written here)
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
struct outer {
  struct set *s;
};

void outer_clear(struct outer *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a))
{
  tree_dispose(a->s->root);  // <- here
}
