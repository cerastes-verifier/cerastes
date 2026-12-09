// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_holder.c
// Pins: 0073 item 4 (home M8): `s == NULL || cerastes_owns_block(s)` over a structure that holds a tree (a holder) is a guarded block site covering a tree leaf: `unsupported_annotation` at the clause (the written instance of item 5 is over a pointer to a node only)
// Pre-registered from record 0073 items 4 and 5 and own_list_reject_guarded_site.c, before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
};

void touch(struct set *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))  // <- here
{
  (void)s;
}
