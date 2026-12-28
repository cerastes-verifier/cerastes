// Source of chain_cond.vpr(+.map) in this directory, a lint fixture of ChainConditionTests (record 0073 item 19): a chain read under `&&`, `||` (a `bool`), `?:` (a pointer), a merged condition of two
// places and, under `i > -1`, a chain of two links.
// Produced by: cerastes verify chain_cond.c --std=c23 --keep-vpr (the S18 build with Part U, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these four header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
int reads(struct node *n, int have, bool flag, struct node *p, int i)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = have && n->next->value > 0;
  v = flag || n->next->value > 0;
  v = p != NULL ? n->next->value : 0;
  v = (have && n->next->value > 0) || (flag && n->next->value < 0);
  if (i > -1 && n->next->next->value > 0) {
    v = 0;
  }
  return v;
}
