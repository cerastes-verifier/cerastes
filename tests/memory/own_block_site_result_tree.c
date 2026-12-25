// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, question 1421: the same over a tree
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_touch([[maybe_unused]] struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
}

struct tree *tree_through(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  tree_touch(t);
  return t;
}
