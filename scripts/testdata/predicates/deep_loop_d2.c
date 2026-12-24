// Source of deep_loop_d2.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17).
// Produced by: cerastes verify deep_loop_d2.c --std=c23 --keep-vpr (the S13 build with Part F, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void loop2(void)
{
  struct node *a = (struct node *)calloc(1, sizeof(struct node));
  if (a == NULL) { abort(); }
  struct node *b = (struct node *)calloc(1, sizeof(struct node));
  if (b == NULL) { abort(); }
  a->next = b;
  struct node *h = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && (h == NULL || cerastes_owns_block(h)))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i = i + 1; }
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) { struct node *x = h->next; free(h); h = x; }
}
