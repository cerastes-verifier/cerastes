// Source of chain_mutual.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_mutual.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int size; };
struct folder { CERASTES_OWNING struct item *items; int id; };
struct cab { CERASTES_OWNING struct folder *root; };
int deep(struct cab *c)
    CERASTES_REQUIRES(cerastes_owns_block(c))
    CERASTES_ENSURES(r, cerastes_owns_block(c))
{
  if (c->root != NULL && c->root->items != NULL && c->root->items->sub != NULL) {
    return c->root->items->sub->id;
  }
  return 0;
}
