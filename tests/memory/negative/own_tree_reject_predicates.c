// expect: rejected cerastes-predicate @ L15
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 2 and question 565 (home M8): a user's predicate whose block atom is over a tree node is refused as it is for a list node (tag `predicate`): only the predicates cerastes writes get the new shapes
// Pre-registered from record 0073 item 2 and own_list_reject_predicates.c, before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

CERASTES_PREDICATE bool tree_p(struct tree *t)  // <- here
{
  return cerastes_owns_block(t);
}

void use_it(struct tree *t)
    CERASTES_REQUIRES(tree_p(t))
{
  (void)t;
}
