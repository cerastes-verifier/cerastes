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
  { struct tree *a = i ? t : u; tree_dispose(a); }
  { struct tree *a = i ? u : t; tree_dispose(a); }
}
void k2(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  { int a = t->value; tree_tag(t, a); }
  { int a = t->value / 2 + 1; tree_tag(t, a); }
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
  { int a = b->k; tree_tag(t, a); }
  { struct tree *a = b->plain; tree_dispose(a); }
  free(b);
}
