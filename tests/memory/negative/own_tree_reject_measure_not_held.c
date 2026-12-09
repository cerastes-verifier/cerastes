// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_dispose_written.c
// Pins: 0073 item 10 and 'Not built' (home M8): a function in a recursion cycle whose `decreases` is an instance the `requires` does not hold (`requires` holds nothing about `t`): `unsupported_annotation` at the `decreases` clause naming M8
// Pre-registered from record 0073 item 10 and 'Not built', before any run; one rejection (UNSURE: the tag and the clause: `unsupported_annotation` at the `decreases`, as own_list_reject_measure_no_instance.c)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_walk(struct tree *t)
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))  // <- here
{
  if (t != NULL) {
    tree_walk(t->left);
  }
}
