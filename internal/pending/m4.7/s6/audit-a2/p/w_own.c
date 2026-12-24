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

void t(struct tree *t, struct tree *u, int i)
    CERASTES_REQUIRES(t != NULL && u != NULL && cerastes_owns_block(t) && cerastes_owns_block(u))
{
  tree_tag(i ? t : u, 3);
  tree_dispose(t);
  tree_dispose(u);
}
struct pbox { struct tree *plain; };
void t2(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct pbox *b = (struct pbox *)malloc(sizeof(struct pbox)); if (b == NULL) { abort(); } b->plain = t;
  tree_tag(b->plain, b->plain->value);
  free(b);
  tree_dispose(t);
}
