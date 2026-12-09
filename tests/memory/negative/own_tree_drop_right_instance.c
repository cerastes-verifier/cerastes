// expect: error leak @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_inserted.c
// Pins: 0073 items 7 and 12 (the second link dropped, under an instance; Audit A issue 1 (c), probe E4): `t->right = NULL` while the right link holds a tree: that tree's instance is held and is neither null nor a leaf's value: one `leak` at the closing brace
// Pre-registered from record 0073 items 7 and 12 and the auditor's probe E4, before any run; one error First-run correction (question 160): run 4's front end rejected the file (`logical_operand_parentheses`) because the `requires` was written `t == NULL || cerastes_owns_block(t) && t != NULL`; the instance is now parenthesized; no expect line changed.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_drop_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  t->right = NULL;
}  // <- here
