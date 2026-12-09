// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/own_tree_site_touch.c
// Pins: 0073 item 4 (a strengthened postcondition at a site's return): `tree_touch_twice` promises `t->value == 3` but the second call leaves 2: one `postcondition` at the closing brace
// Pre-registered from record 0073 item 4, before any run; one error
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
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == 3)
{
  tree_touch(t, 1);
  tree_touch(t, 2);
}  // <- here
