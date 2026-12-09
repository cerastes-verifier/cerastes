// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and 'Not built' (home M8): a written measure over a loaded leaf (`t->left`) rather than a parameter whose instance the `requires` holds: `unsupported_annotation` at the clause, naming M8. A measure over the result is not expressible (the result's name is not in scope of a `decreases`: no file pins it)
// Pre-registered from record 0073 item 10 and 'Not built', before any run; one rejection (UNSURE: the tag; the front end may instead refuse the clause as an annotation the checks do not read, `frontend-error`: the first run fixes the kind)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_walk(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_DECREASES(t == NULL || t->left == NULL || cerastes_owns_block(t->left))  // <- here
{
  if (t != NULL) {
    tree_walk(t->left);
  }
}
