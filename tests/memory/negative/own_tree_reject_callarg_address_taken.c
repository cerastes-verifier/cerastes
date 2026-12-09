// expect: rejected cerastes-unsupported_expression @ L33
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose.c
// Pins: 0073 item 11 and 'Not built' (home M8): `f(v->m)` with `v` address-taken (item 9's variable must not have its address taken): `unsupported_expression` at the argument
// Pre-registered from record 0073 item 11 and 'Not built', before any run; one rejection (UNSURE: the address-of `&t` of a pointer parameter may be refused earlier, at its own line, by another rule) First-run correction (question 160): the run showed two rejections (one per call, L30 and L31) and C++ warning #550-D for `pp`; the second call and the `free` are gone and `pp` is tested, so one rejection at the one call; the expect line's number is the one call's line in the edited program (the statement is the first call, the tag is the same).
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void tree_drop_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  struct tree **pp = &t;
  if (pp == NULL) {
    abort();
  }
  tree_dispose(t->left);  // <- here
}
