// expect: error null-dereference @ L45
// mode: c23, c++20
// twin: tests/memory/own_tree_result_maybe.c
// Pins: 0073 item 5 (no `r != NULL` beside the instance): the caller dereferences the result of `tree_maybe` with no null test: one `null-dereference` at the access
// Pre-registered from record 0073 item 5, before any run; one error (UNSURE: the inserted `unfold` of a possibly-null `t` brings no second row; the line is the store)
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

struct tree *tree_maybe(int make)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  if (make == 0) {
    return NULL;
  }
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = make;
  return n;
}

int main(void)
{
  struct tree *t = tree_maybe(1);
  t->value = 5;  // <- here
  tree_dispose(t);
  return 0;
}
