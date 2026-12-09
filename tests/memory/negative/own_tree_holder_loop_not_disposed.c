// expect: error leak @ L46
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_loop_dispose.c
// Pins: 0073 items 11 and 14 (the loop over holders, the tree never disposed): the iteration frees the holder without disposing the tree stored through it: the tree's instance is held when the iteration ends and the loop does not carry it: one `leak` at the loop body's closing brace
// Pre-registered from record 0073 items 11 and 14, before any run; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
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

void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct set *s = (struct set *)malloc(sizeof(struct set));
    if (s == NULL) {
      abort();
    }
    s->root = tree_new(i);
    free(s);
    i++;
  }  // <- here
}
