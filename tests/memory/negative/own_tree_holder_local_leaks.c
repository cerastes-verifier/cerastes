// expect: error leak @ L50
// mode: c23, c++20
// twin: tests/memory/own_tree_holder_local.c
// Pins: 0073 items 11 and 12 (a local holder: the tree stored through it never disposed): `main` stores `tree_new(1)` into `s->root` and frees the holder without disposing the tree: the tree's instance is held at `free(s)` and at the end: one `leak` at the closing brace
// Pre-registered from record 0073 items 11 and 12, before any run; one error (UNSURE: whether `free(s)` itself is also reported, as own_tree_holder_release_leak.c: no, there it is the closing brace alone)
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

struct set *set_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->root == NULL)
{
  struct set *s = (struct set *)malloc(sizeof(struct set));
  if (s == NULL) {
    abort();
  }
  s->root = NULL;
  return s;
}

int main(void)
{
  struct set *s = set_new();
  s->root = tree_new(1);
  free(s);
  return 0;
}  // <- here
