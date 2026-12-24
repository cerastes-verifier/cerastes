// Source of chain_switch.vpr(+.map) in this directory, a lint fixture of ChainUnfoldTests (record 0073 item 18).
// Produced by: cerastes verify chain_switch.c --std=c23 --keep-vpr (the S13 build with Parts F and V, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
int head_kind(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  switch (s->head->value) {
    case 1:
      return 1;
    default:
      return 2;
  }
}
int second_kind(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL && 0 <= k)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int c = 0;
  int i = 0;
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(n != NULL && 0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n->next == NULL) {
      break;
    }
    switch (n->next->value) {
      case 1:
        c = 1;
        break;
      default:
        c = 0;
        break;
    }
    i = i + 1;
  }
  return c;
}
