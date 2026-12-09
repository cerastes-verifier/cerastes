// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_pair_two_empty_trees.c
// Pins: 0073 items 6 and 12 (leaks beside two possibly-empty instances): `trees_drop_first` holds the instances over `a` and `b` and hands back only `b`'s: the tree `a` owns may be non-empty and is neither freed nor handed back: one `leak` at the closing brace (the null exemption hides no token)
// Pre-registered from record 0073 items 6 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_drop_first(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES(b == NULL || cerastes_owns_block(b))
{
  (void)a;
  (void)b;
}  // <- here
