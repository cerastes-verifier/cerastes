#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
struct box { struct tree *plain; int k; };
void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}
void tree_tag(struct tree *t, int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t))
{
  t->value = v > 100 ? 100 : v;
}
struct pbox { struct tree *plain; };
void freed(struct tree *t, struct tree *u)
    CERASTES_REQUIRES(t != NULL && u != NULL && cerastes_owns_block(t) && cerastes_owns_block(u))
{
  struct pbox *b = (struct pbox *)malloc(sizeof(struct pbox));
  if (b == NULL) {
    abort();
  }
  b->plain = t;
  tree_dispose(t);
  tree_tag(u, b->plain->value);  // must fail: the node is freed
  free(b);
  tree_dispose(u);
}
void folded_other(struct tree *t, struct tree *u)
    CERASTES_REQUIRES(t != NULL && u != NULL && cerastes_owns_block(t) && cerastes_owns_block(u))
{
  struct pbox *b = (struct pbox *)malloc(sizeof(struct pbox));
  if (b == NULL) {
    abort();
  }
  b->plain = t;
  tree_tag(u, b->plain->value);  // t is not unfolded by a call on u: permission
  free(b);
  tree_dispose(t);
  tree_dispose(u);
}
void own_ok(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct pbox *b = (struct pbox *)malloc(sizeof(struct pbox));
  if (b == NULL) {
    abort();
  }
  b->plain = t;
  tree_tag(t, b->plain->value);
  int v = 0;
  tree_tag(t, 100 / v);  // must fail: division by zero, at the argument
  free(b);
  tree_dispose(t);
}
