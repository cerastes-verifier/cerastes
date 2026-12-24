// Source of chain_holder.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_holder.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
int third(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head != NULL && s->head->next != NULL && s->head->next->next != NULL) {
    return s->head->next->next->value;
  }
  return 0;
}
