// Source of chain_node.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_node.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void set_second(struct node *n, int v)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL) {
    n->next->value = v;
  }
}
