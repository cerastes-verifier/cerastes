// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/own_tree_result_node.c
// Pins: 0073 item 6 (`a == b != NULL` at a call whose two instances are over one predicate): `tree_node(x, x, 3)` hands one tree for both instances: the pair row `a == null || a != b` fails: one `permission` at the call
// Pre-registered from record 0073 item 6, before any run; one error (UNSURE: no second error from the leak row at the end of `main`, the call having consumed `x` once)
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

struct tree *tree_node(struct tree *a, struct tree *b, int v)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES(res, (res == NULL || cerastes_owns_block(res)) && res != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = a;
  n->right = b;
  n->value = v;
  return n;
}

int main(void)
{
  struct tree *x = tree_node(NULL, NULL, 1);
  struct tree *z = tree_node(x, x, 3);  // <- here
  tree_dispose(z);
  return 0;
}
