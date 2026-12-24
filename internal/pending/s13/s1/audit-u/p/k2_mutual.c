#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct kids;
struct dir { CERASTES_OWNING struct kids *kids; int value; };
struct kids { CERASTES_OWNING struct kids *next; CERASTES_OWNING struct dir *dir; };
// OK a mutual pair
int k2a(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(r, L(d)) {
  if (d->kids == NULL || d->kids->dir == NULL) { return 0; }
  d->kids->dir->value = 4;
  CERASTES_CHECK(d->kids->dir->value == 4);
  return d->kids->dir->value;
}
// W the inner one made its own ancestor
void k2b(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(L(d)) {
  if (d->kids == NULL || d->kids->dir != NULL) { return; }
  d->kids->dir = d;
}
// W the inner one lost
void k2c(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(L(d)) {
  if (d->kids == NULL || d->kids->dir == NULL) { return; }
  d->kids->dir->value = 4; d->kids->dir = NULL;
}
