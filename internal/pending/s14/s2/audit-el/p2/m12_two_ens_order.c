#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
void f(struct node *a, struct node *b, struct node *c)
    CERASTES_REQUIRES(a != NULL && cerastes_owns_block(a) && b != NULL && cerastes_owns_block(b))
    CERASTES_REQUIRES(c != NULL && cerastes_owns_block(c))
    CERASTES_ENSURES(c != NULL && cerastes_owns_block(c) && a != NULL && cerastes_owns_block(a))
    CERASTES_ENSURES(b != NULL && cerastes_owns_block(b))
{ touch(a); touch(b); touch(c); a->value = 1; if (a->value == 1) return; b->value = 2; }
