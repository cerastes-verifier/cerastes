// Source of chain_tree.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_tree.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void set_left_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL && t->left->right != NULL) {
    t->left->right->value = 7;
  }
  if (t->left != NULL && t->left->left == NULL && t->left->right == NULL) {
    free(t->left);
    t->left = NULL;
  }
}
