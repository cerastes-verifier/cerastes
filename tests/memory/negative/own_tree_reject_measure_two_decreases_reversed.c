// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and 'Not built' (home M8) and probe q3l_two_decreases_reversed: an integer `decreases` FOLLOWED by a written instance measure: the same refusal as the other order, `unsupported_annotation` at the instance clause naming M8 (the reader looked only at the first clause: the audit's issue 1; today the backstop in check.cpp reports `unsupported_expression` at the same line, so this pin FAILS until the reader is fixed)
// Pre-registered from record 0073 item 10 and 'Not built' and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one rejection (UNSURE until the reader's fix: the tag)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_walk(struct tree *t, int n)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_REQUIRES(n >= 0)
    CERASTES_DECREASES(n)
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))  // <- here
{
  if (t != NULL) {
    tree_walk(t->left, n);
    tree_walk(t->right, n);
    free(t);
  }
}
