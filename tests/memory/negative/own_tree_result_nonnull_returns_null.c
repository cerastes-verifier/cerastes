// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/own_tree_result_nonnull.c
// Pins: 0073 item 5 (the comparison beside the result instance): `tree_new` returns NULL where it aborted: `r != NULL` fails at that return, one `postcondition` (the instance row holds: the empty instance)
// Pre-registered from record 0073 item 5, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    return NULL;  // <- here
  }
  n->left = NULL;
  n->right = NULL;
  n->value = v;
  return n;
}
