// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 6 and 8: a site over a tree node at a call and at a return: `tree_touch` writes the value and hands the node back; `tree_touch_twice` calls it twice: each call and each return holds two instances over the node's links that may be empty or not (the guarded pair row; the strict row of record 0071 could not prove it)
// Pre-registered from record 0073 items 4 and 6, before any run; verifies in both modes (UNSURE: the proof of `a != b` for two held non-null instances rests on their liveness cells)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_touch(struct tree *t, int v)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == v)
{
  t->value = v;
}

void tree_touch_twice(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == 2)
{
  tree_touch(t, 1);
  tree_touch(t, 2);
}
