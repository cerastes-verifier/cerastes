// Source of deep_landing_d2.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17).
// Produced by: cerastes verify deep_landing_d2.c --std=c23 --keep-vpr (the S13 build with Part F, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void in_loop(struct stack *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *a = s->head;
  struct node *b = a->next;
  if (b == NULL) { abort(); }
  b->value = 1;
  CERASTES_DECREASES(n)
  while (n > 0) {
    if (n == 7) { return; }
    n = n - 1;
  }
}
