// Source of deep_tree_d3.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17).
// Produced by: cerastes verify deep_tree_d3.c --std=c23 --keep-vpr (the S13 build with Part F, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void third(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) { return; }
  struct tree *l = t->left;
  if (l == NULL) { return; }
  struct tree *m = l->right;
  if (m == NULL) { return; }
  m->value = 1;
}
