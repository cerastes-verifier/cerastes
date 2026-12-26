// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 1620
// Pins: 0077 item 5 (the nested blocks over the links of the passed node): a walk down the right spine that stores a written record into each left child
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; verifies in both modes
// Long tier (S14, question 1420 not taken): 797 s in c++20 on clang4, 4 runs at a time (2026-12-26); 265 s in c23 on the workstation; the small form is tests/memory/own_walk_items_fill_first.c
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
      r->x = 0;
      t->left->rec = r;
    }
    t = t->right;
  }
}
