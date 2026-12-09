// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_unfold_inserted.c
// Pins: 0073 item 8 (the held row of the second link alone; Audit A issue 1 (c), probe E7): the right child is freed but the link `t->right` keeps pointing to it: the return's fold on demand needs the tree `t->right` owns, which is gone: one `permission` at the closing brace (the non-leaf path folds `c` back, so that only the freed path fails) (the first link's held row passes)
// Pre-registered from record 0073 item 8 and the auditor's probe E7, before any run; one error First-run correction (question 160): run 4's front end rejected the file (`logical_operand_parentheses`) because the `requires` was written `t == NULL || cerastes_owns_block(t) && t != NULL`; the instance is now parenthesized;  Run 5 then passed the file with the line it had; the re-read of Audit A (A-2) found that it failed the same way without the `free` (reading `c->left` and `c->right` opens `c`, and on the non-leaf path it was never folded back), so the scenario is isolated: the non-leaf branch now folds `c` back (`} else { CERASTES_FOLD(...); }`) and only the freed path reports; the expect line moved from L27 to L29 (two lines added).
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_free_right_dangling(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  struct tree *c = t->right;
  if (c != NULL) {
    struct tree *cl = c->left;
    struct tree *cr = c->right;
    if (cl == NULL && cr == NULL) {
      free(c);
    } else {
      CERASTES_FOLD(cerastes_owns_block(c));
    }
  }
}  // <- here
