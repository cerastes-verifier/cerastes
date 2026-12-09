// expect: rejected cerastes-missing_decreases @ L16
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_mutual_dispose.c
// Pins: 0073 item 10 (an implied measure needs EXACTLY one instance over a bare parameter): a recursive function whose `requires` holds two instances and has no `decreases` is a missing measure: `missing_decreases` at its definition
// Pre-registered from record 0073 item 10, before any run; one rejection (UNSURE: the line is the definition's first line; the body is not meant to verify: the rejection comes first)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_walk(struct tree *a, struct tree *b)  // <- here
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  (void)b;
  if (a != NULL) {
    trees_walk(a->left, NULL);
    trees_walk(a->right, NULL);
    free(a);
  }
}
