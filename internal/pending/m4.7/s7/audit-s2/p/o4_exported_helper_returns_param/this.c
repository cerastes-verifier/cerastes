#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct node { int v; struct node *next; };
struct node *make(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
void drop(void)
    CERASTES_ENSURES(1 == 1)
{
    struct node *n = make(1);
    if (n != NULL) { free(n); }
}
int *clear(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, r == p && cerastes_owns(*p))
{
    *p = 0;
    return p;
}
int count(void)
    CERASTES_ENSURES(1 == 1)
{
    static int n;
    clear(&n);
    return n;
}
