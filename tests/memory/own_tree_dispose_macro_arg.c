// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5f5 session 3's item 1 (the re-read I1, issue 1a) and 0073 item 11: a void call written as a macro ARGUMENT on the invocation's line (`#define ID(x) x`, `ID(tree_dispose(t->left));`) is not a macro-wrapped void call (both of its positions are on one line, so the encoder's `macro_site` position report, not a front-end node, leaves the call unwrapped): item 1's peel does not apply and item 11's argument rewriting does, as before item 1 (the base verified it): the program verifies, `tree_dispose(t->right)` on the next line is the same call written plainly
// Pre-registered from the item-1 re-read (build/m4.5f5/s3/auditor-report-1.md, issue 1; the auditor's probe p1a.c), before any run on the fixed binary; verifies in both modes (the base binary verified it; the fixed binary must not refuse it)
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
  tree_dispose(t->right);
  free(t);
}
