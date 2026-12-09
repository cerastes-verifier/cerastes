// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_adopt_left.c
// Pins: 0073 item 12 (leaks): `tree_adopt_left` does not store `c`: the block site of `c` is still held at the end and its instances are not handed back: one `leak` at the closing brace (the `ensures` drops the clause about `t->left`)
// Pre-registered from record 0073 items 4 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_adopt_left(struct tree *t, struct tree *c)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->left == NULL && cerastes_owns_block(c))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  (void)t;
  (void)c;
}  // <- here
