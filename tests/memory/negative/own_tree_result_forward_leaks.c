// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/own_tree_result_handed_on.c
// Pins: 0073 items 5 and 12 (a received result not handed on): `tree_forward` receives the instance of `tree_new`'s result and returns NULL: the received tree is held at the end and the returned value (null) is the only exemption: one `leak` at the closing brace
// Pre-registered from record 0073 items 5 and 12, before any run; one error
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
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = v;
  return n;
}

struct tree *tree_forward(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tree *n = tree_new(v);
  (void)n;
  return NULL;
}  // <- here
