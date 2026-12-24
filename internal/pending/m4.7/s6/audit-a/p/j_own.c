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
void k1(struct tree *t, struct tree *u, int i)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
{
  tree_dispose(i ? t : u);
  tree_dispose(i ? u : t);
}
void k2(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  tree_tag(t, t->value);
  tree_tag(t, t->value / 2 + 1);
  tree_dispose(t);
}
void k3(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->plain = t;
  b->k = 3;
  tree_tag(t, b->k);
  tree_dispose(b->plain);
  free(b);
}
