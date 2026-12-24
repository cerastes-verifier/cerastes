// Source of chain_loop.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_loop.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
int count_neg(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, 0 <= r)
{
  int c = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= c && c <= 1)
  while (n != NULL) {
    if (n->next != NULL && n->next->value < 0) {
      c = 1;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return c;
}
