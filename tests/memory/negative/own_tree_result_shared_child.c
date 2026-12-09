// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_tree_result_node.c
// Pins: 0073 items 5 and 8 (closes the NEW mutation group of the sibling row at the result's return, viper_mutate.py's lane): the returned node holds ONE tree as both children (`n->left = a; n->right = a;` each store passes the value rule by the held instance, which a store does not consume): the fold on demand's sibling row `res->left == null || res->left != res->right` fails: one `permission` at the return
// Pre-registered from record 0073 items 5 and 8 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error (UNSURE: the line is the return; the leak row adds nothing: the shared tree is the returned node's)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_two(struct tree *a, int v)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = a;
  n->right = a;
  n->value = v;
  return n;  // <- here
}
