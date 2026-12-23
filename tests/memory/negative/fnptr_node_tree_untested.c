// expect: error null-dereference @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_node_tree.c
// Pins: record 0076 item 9 (D5): a tree node's callback may be null
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  fn_t *cb;
};

struct tree *leaf(void)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  t->cb = inc;
  return t;
}

int run(struct tree *t, int x)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  return t->cb(x);  // <- here
}
