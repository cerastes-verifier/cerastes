#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
struct node { int v; struct node *next; };
struct node *make(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
