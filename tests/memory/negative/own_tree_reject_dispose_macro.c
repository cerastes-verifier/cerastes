// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 11 (home M8, decision 0069 item 4; the owner's answer 2 at session 2's close: item 11's macro forms stay in M8) and M4.5f5 session 3's item 1: a void call through a function-like macro is now peeled to the call itself (`#define DISPOSE(t) tree_dispose(t)`, `DISPOSE(t->left);` as a whole expression statement), but its argument `t->left` is item 11's argument form on a call that COMES FROM A MACRO EXPANSION, which the reader does not rewrite (M8): the call is refused at the INVOCATION line, never at the `#define`, and never reaches item 11's local; the same call written `tree_dispose(t->right)` on the next line is item 11's and is not reported
// Pre-registered from record 0073 item 11 and the item-1 briefing (build/m4.5f5/s3/briefings/item1.md), before any run; one rejection at the invocation line (pinned as it behaves: the tag is registered by analogy with own_tree_reject_callarg_from_macro.c, `unsupported_expression`; it may be corrected after the first run with the reason written here, and the line must stay the invocation's)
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

#define DISPOSE(t) tree_dispose(t)

void tree_drop(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  DISPOSE(t->left);  // <- here
  tree_dispose(t->right);
  free(t);
}
