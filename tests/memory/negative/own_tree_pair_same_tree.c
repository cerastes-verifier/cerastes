// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_tree_pair_distinct.c
// Pins: 0073 item 6 (`a == b != NULL` at a call): `trees_pass_same` passes its one non-null tree for both instances of `trees_keep_two`: the pair row `a == null || a != b` fails: one `permission` at the call ("passes the same pointer for ... to `trees_keep_two`, which needs both, but they may be the same object")
// Pre-registered from record 0073 item 6, before any run; one error (UNSURE: Silicon's own exhale of the second unit stands behind the row)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void trees_keep_two(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  (void)a;
  (void)b;
}

void trees_pass_same(struct tree *a)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL)
    CERASTES_ENSURES(a == NULL || cerastes_owns_block(a))
{
  trees_keep_two(a, a);  // <- here
}
