// expect: rejected cerastes-unsupported_expression @ L29
// mode: c23, c++20
// twin: tests/memory/own_tree_callarg_clear.c
// Pins: 0073 item 11 and deviation D-2 (home M8, decision 0069 item 4; edg-backend's probe p10): the store form whose call comes from a MACRO expansion (`#define ID(p) id(p)`, `t->left = ID(t->left);`) is refused by the reader at that line, naming M8; the same store written without the macro (`t->right = id(t->right)`, the next line of the probe) is item 11's and verifies
// Pre-registered from record 0073 item 11 and D-2 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one rejection (pinned as it behaves)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *id(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  return t;
}

#define ID(p) id(p)

void tree_macro_store(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    t->left = ID(t->left);  // <- here
    t->right = id(t->right);
    free(t);
  }
}
