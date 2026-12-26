// expect: error leak @ L35
// mode: c23, c++20
// timeout: 2280
// twin: tests/long/memory/own_walk_child_payload_set.c
// Pins: 0077 item 5, the nested blocks before the step: the left child of the passed node holds a record without a written value
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 5: every row of the step is reported as `leak` at the closing brace
// Long tier (S14, question 1420 not taken): 1121 s in c23 on clang4, 4 runs at a time (2026-12-26); 405 s in c23 on the workstation
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int x;
};

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  CERASTES_OWNING struct record *rec;
};

void tree_fill_left(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (t->left != NULL && t->left->rec == NULL) {
      struct record *r = (struct record *)malloc(sizeof(struct record));
      if (r == NULL) {
        abort();
      }
      t->left->rec = r;
    }
    t = t->right;
  }  // <- here
}
