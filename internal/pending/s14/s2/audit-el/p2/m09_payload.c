#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
struct item { int *data; CERASTES_OWNING struct item *next; int a[3]; };
void ti(struct item *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(h == NULL || cerastes_owns_block(h)) { }
struct item *f(struct item *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r) && r->a[1] == 3)
{ ti(h); struct item *k = h; k->a[1] = 3; return k; }
