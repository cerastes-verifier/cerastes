#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
struct node { int v; struct node *next; };
struct node *make(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
void drop(void)
    CERASTES_ENSURES(1 == 1)
{
    struct node *n = make(1);
    if (n != NULL) { free(n); }
}
int f(void)
    CERASTES_ENSURES(1 == 1)
{
    static int n;
    int *p = &n;
    assert(p);
    assert(p != NULL);
    return *p;
}
