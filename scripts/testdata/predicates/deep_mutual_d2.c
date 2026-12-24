// Source of deep_mutual_d2.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17).
// Produced by: cerastes verify deep_mutual_d2.c --std=c23 --keep-vpr (the S13 build with Part F, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int size; };
struct folder { CERASTES_OWNING struct item *items; int id; };
struct cab { CERASTES_OWNING struct folder *root; };
void second(struct cab *c)
    CERASTES_REQUIRES(cerastes_owns_block(c) && c->root != NULL)
    CERASTES_ENSURES(cerastes_owns_block(c))
{
  struct folder *f = c->root;
  struct item *i = f->items;
  if (i == NULL) { abort(); }
  i->size = 1;
}
