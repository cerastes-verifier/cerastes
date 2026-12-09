// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/own_tree_result_nonnull.c
// Pins: 0073 item 5 and 'Not built' (home M8, 0069 item 4 per contract): an instance in a `requires` beside a block site over the result in the `ensures`: the page tells users to write the result as an instance: `unsupported_annotation` at the `ensures` clause naming M8
// Pre-registered from record 0073 item 5 and 'Not built', before any run; one rejection (UNSURE: the clause line: the `ensures`, as the `requires` of own_list_reject_instance_beside_site.c) First-run correction (question 160): the rejection stands at the `requires` clause (line 17: "an atom beside an instance of a predicate in one contract"), not at the `ensures`; the expect line moved from L18 to L17 (the marker moved with it).
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_wrap(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))  // <- here
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = t;
  n->right = NULL;
  n->value = 0;
  return n;
}
