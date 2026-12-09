// expect: error lifetime @ L19
// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 4 (the returned pointer's range row, "returns `q`, which may point outside the structures this function holds"; closes the mutation groups of that row for a three-member node): a function that returns its parameter `q` as the site over the result: the function holds nothing at `q`: `permission` at the return
// Pre-registered from record 0073 item 4 and the mutation lane's owed groups, before any run; First-run correction (question 160): the build reports `lifetime` (uses `q` after the object it points to may have ended) and `permission` (returns without owning the whole allocation `r` points to) at the return; the range row (which may point outside the structures) did not report here, so this twin does not close that row's mutation group
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_pass(struct tree *q)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  return q;  // <- here
}
