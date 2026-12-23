// Source of list_call_leaf.vpr(+.map) in this directory, a lint fixture of LeafPlaceTests (record 0073 item 14's contrast: the fold on demand over a loaded leaf `n->next` at a call OUTSIDE a loop is the first instance of its predicate and makes no empty instance of its own: 0071's Viper).
// Produced by: cd <a directory with this file's body, named p.c> && build/cerastes verify p.c --std=c23 --keep-vpr   (the Part B build, M4.5f5 session 2, 2026-12-09; it verifies); the .vpr and .map are copied unedited (the map holds item 15's wording after the rule's rewrite).
// (The .map names the source lines of the file WITHOUT these header lines, under its original name p.c.)
// expect: verified
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void take(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  struct node *m = n->next;
  free(n);
  CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
  while (m != NULL) {
    struct node *next = m->next;
    free(m);
    m = next;
  }
}

void g(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  if (n != NULL) {
    struct node *next = n->next;
    n->next = NULL;
    take(n);
    CERASTES_INVARIANT(next == NULL || cerastes_owns_block(next))
    while (next != NULL) {
      struct node *x = next->next;
      free(next);
      next = x;
    }
  }
}
