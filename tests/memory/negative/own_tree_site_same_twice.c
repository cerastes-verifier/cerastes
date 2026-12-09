// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_tree_site_touch.c
// Pins: 0073 items 4 and 6 (`a == b != NULL` at a call, the sites): one node passed for both block sites of one call: the second site's held row fails after the first consumed the block (the pair row of their instances is never reached first, as for own_list_pair_same_stack.c): one `permission` at the call
// Pre-registered from record 0073 items 4 and 6, before any run; one error (UNSURE: as own_list_pair_same_stack.c)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_touch_both(struct tree *a, struct tree *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  (void)a;
  (void)b;
}

void tree_touch_same(struct tree *t)
    CERASTES_REQUIRES(cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  tree_touch_both(t, t);  // <- here
}
