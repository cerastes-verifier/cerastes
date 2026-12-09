// expect: rejected cerastes-unsupported_expression @ L36
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_dispose_root.c
// Pins: 0073 item 11 "Through a holder" (home M8, with M4.5f5 session 3's item 1): a call from a macro expansion with a holder's argument, `DISPOSE(s->root);` (`#define DISPOSE(t) tree_dispose(t)`): the void call is peeled out of the macro's position wrapper, but the argument rewriting stays off for a call that comes from a macro expansion: refused at the INVOCATION line, never at the `#define`, naming M8
// Pre-registered from record 0073 items 11 and the item-1 briefing, before any run; one rejection at the invocation (the tag registered by analogy with own_tree_reject_dispose_macro.c)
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

#define DISPOSE(t) tree_dispose(t)

void set_drop(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  DISPOSE(s->root);  // <- here
  s->root = NULL;
}
